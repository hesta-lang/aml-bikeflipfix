# Build dependencies

The GitHub Actions workflow fetches the official AML Plugin SDK and AML template headers at build time. The game plugin is built only for `armeabi-v7a` (32-bit ARM), targeting Android API 24+.

The generated shared library is uploaded as the `BikeFlipFix-ARM32` workflow artifact. It is not a release until it has also been tested in GTA SA Android 2.00 with AML Core 1.3.0+.
