#include "CardScanner.h"
#include "CameraService.h"
#include "QtCameraProvider.h"
#include "QtCameraPreviewSource.h"
#include "NullGimbalController.h"
#include "NullZoomController.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    infrastructure::QtCameraProvider cameraProvider;
    infrastructure::QtCameraPreviewSource cameraPreviewSource;
    infrastructure::NullGimbalController gimbalController;
    infrastructure::NullZoomController zoomController;
    application::CameraService cameraService(cameraProvider, cameraPreviewSource,
                                            gimbalController, zoomController);
    CardScanner window(cameraService);
    window.show();

    return app.exec();
}
