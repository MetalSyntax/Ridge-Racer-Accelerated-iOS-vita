#pragma once
// Configuración propia de este juego (el resto de source/ es común a los ports iOS; maestra: Asphalt-Audi-RS3-iOS-vita).
#define PORT_NAME "Ridge Racer Accelerated"
#define PORT_SLUG "ridgeracer"
#define PORT_EXEC "Ridge"               // CFBundleExecutable
#define PORT_ARCH "armv6"              // universal armv6+armv7: armv6 = ARM puro (armv7 es Thumb-2)
#define PORT_ROTATION 1                // Info.plist sin orientación; el juego gira con setStatusBarOrientation (corregir en consola)
#define PORT_2D 0
#define PORT_STRETCH 0
#define PORT_SYSTEM_VERSION "3.1.3"    // MinimumOSVersion 3.0
#define PORT_DEVICE_MACHINE "iPhone2,1" // 3GS
#define GLES_POOL_MB 16
#define PORT_GL_DIAG 0
#define PORT_ACCEL_FROM_STICK 1        // carreras con tilt: el stick izquierdo inclina el teléfono
#define PORT_SCREEN_W 320
#define PORT_SCREEN_H 480
#define PORT_SCREEN_SCALE 1.0f
