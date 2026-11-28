#!/bin/bash
# Build a separate test image from the device's existing initramfs.
set -euo pipefail

original=/boot/initramfs.img
output=/boot/initramfs-early-splash-test.img
logo=/boot/splash/splash.png

if [[ $EUID != 0 || ! -f $original || ! -f $logo || -e $output ]]; then
    echo "Run as root with $original and $logo present and $output absent." >&2
    exit 1
fi

work=$(mktemp -d /tmp/alvand-early-splash.XXXXXX)
trap 'rm -rf -- "$work"' EXIT
mkdir "$work/root"
unmkinitramfs "$original" "$work/root"
test -f "$work/root/init"
test -x "$work/root/bin/fbsplash"
install -m 0644 "$logo" "$work/root/early-splash.png"

awk '
    /^\[\[ -f "\/mnt\/boot\/\$SPLASH_IMG" \]\] && fbsplash / {
        if (ready != 1) exit 1
        fallback++
        print "early_splash_mark \"reached original draw point\""
        print "if [ \"$early_splash_drawn\" != 1 ]; then"
        print "   " $0
        print "   early_splash_mark \"boot partition draw path finished\""
        print "fi"
        next
    }
    { print }
    $0 == "mount -t devtmpfs none /dev" {
        ready++
        print "early_splash_mark() {"
        print "   if [ -c /dev/kmsg ]; then"
        print "      echo \"<5>alvand-splash: $1\" 2>/dev/null >/dev/kmsg || :"
        print "   fi"
        print "}"
        print "early_splash_mark \"init ready\""
        print "if [ -c /dev/fb0 ] && /bin/fbsplash /early-splash.png; then"
        print "   early_splash_drawn=1"
        print "   early_splash_mark \"embedded logo drawn\""
        print "else"
        print "   early_splash_drawn=0"
        print "   early_splash_mark \"early draw unavailable\""
        print "fi"
    }
    END { if (ready != 1 || fallback != 1) exit 1 }
' "$work/root/init" > "$work/init.patched"
bash -n "$work/init.patched"
cat "$work/init.patched" > "$work/root/init"

(
    cd "$work/root"
    find . -print0 | cpio --null --quiet -o -H newc | gzip -n -9
) > "$work/image"
gzip -t "$work/image"
install -m 0644 "$work/image" "$output"
printf 'Test image created at %s\n' "$output"
