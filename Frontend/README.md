# AlvandMonitor_FrontEnd

cat > /etc/fonts/conf.d/99-bedui-reject-fonts.conf <<'EOF'
<?xml version="1.0"?>
<!DOCTYPE fontconfig SYSTEM "urn:fontconfig:fonts.dtd">
<fontconfig>
  <selectfont>
    <rejectfont>
      <glob>/usr/share/fonts/truetype/noto/*</glob>
      <glob>/usr/share/fonts/opentype/noto/*</glob>
      <glob>/usr/share/fonts/truetype/droid/*</glob>
      <glob>/usr/share/fonts/truetype/lato/*</glob>
      <glob>/usr/share/fonts/opentype/cantarell/*</glob>
    </rejectfont>
  </selectfont>
</fontconfig>
EOF
fc-list | wc -l
time fc-match -s "Anton" > /dev/null


- - ## Document and ReadME Comming SoOn ... 

