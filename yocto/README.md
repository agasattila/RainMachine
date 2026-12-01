## Yocto / Embedded Linux Support

This is a custom Yocto layer (`meta-rainmachine`) for cross-compiling the application and integrating it into a minimal ARM64 Linux image.

The application recipe fetches the source code directly from the GitHub repository and uses Yocto's CMake integration to build and package the application.

The image includes:

- A minimal ARM64 Linux system
- The RainMachine application
- The original input datasets
- Project documentation

### Building the Image

Add the supplied layer to an existing Yocto build environment:

```bash
bitbake-layers add-layer /path/to/RainMachine/yocto/meta-rainmachine
```

Set the target machine in `conf/local.conf`:

```bitbake
MACHINE = "qemuarm64"
```

Build the image:

```bash
bitbake rainmachine-image
```

### Running the Image

```bash
runqemu qemuarm64 rainmachine-image nographic
```

After booting the target system, the application can be executed directly:

```bash
RainMachine calibration /usr/share/RainMachine/data/calibration.txt
RainMachine map /usr/share/RainMachine/data/map.txt
```

### Demo image

[https://nextcloud.attilaagas.eu/s/eCbJq8wnewy4NYx](https://nextcloud.attilaagas.eu/s/eCbJq8wnewy4NYx)

Usage:
```
sudo apt install qemu-system-arm
cd <downloaded directory>
chmod +x run.sh
run.sh
```
