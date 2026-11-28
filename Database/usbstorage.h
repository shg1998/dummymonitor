#ifndef USBSTORAGE_H
#define USBSTORAGE_H

#include <QString>

// USB flash helpers shared by the exporters of the Database service (RawEcgExporter, RawEcgRecorder).
// Same mount point as SetupWizard (Upgrade). Everything here blocks: call it from a worker thread.
namespace UsbStorage
{
    const QString kPath = QStringLiteral("/media/usb");

    // true when the flash is available on kPath. mountedByUs = true when it was mounted here
    // (then the caller should umount() when it is done, so the flash can be pulled out safely)
    bool mount(bool &mountedByUs);

    void sync();
    void umount();      // sync + umount
}

#endif // USBSTORAGE_H
