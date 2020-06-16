#ifndef ZEN_UTILITY_LINUX_GPIO_H_
#define ZEN_UTILITY_LINUX_GPIO_H_

#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <spdlog/spdlog.h>

#define SYSFS_GPIO_DIR "/sys/class/gpio"

namespace Gpio {

inline int gpioExport(unsigned int gpio)
{
    int fileDescriptor, length;
    char commandBuffer[64];

    fileDescriptor = open(SYSFS_GPIO_DIR "/export", O_WRONLY);
    if (fileDescriptor < 0) {
        spdlog::error( "gpioGetValue unable to open gpio {0}",gpio);
        return fileDescriptor;
    }

    length = snprintf(commandBuffer, sizeof(commandBuffer), "%d", gpio);
    if (write(fileDescriptor, commandBuffer, length) != length) {
        spdlog::error( "gpioGetValue unable to export gpio {0}",gpio);
        return fileDescriptor ;

    }
    close(fileDescriptor);
    return 0;
}

inline int gpioUnexport(unsigned int gpio)
{
    int fileDescriptor, length;
    char commandBuffer[64];

    fileDescriptor = open(SYSFS_GPIO_DIR "/unexport", O_WRONLY);
    if (fileDescriptor < 0) {
        spdlog::error( "gpioGetValue unable to open gpio {0}",gpio);
        return fileDescriptor;
    }

    length = snprintf(commandBuffer, sizeof(commandBuffer), "%d", gpio);
    if (write(fileDescriptor, commandBuffer, length) != length) {
        spdlog::error( "gpioGetValue unable to unexport gpio {0}",gpio);
        return fileDescriptor ;
    }
    close(fileDescriptor);
    return 0;
}

inline int gpioSetDirection(unsigned int gpio, unsigned int out_flag)
{
    int fileDescriptor;
    char commandBuffer[64];

    snprintf(commandBuffer, sizeof(commandBuffer), SYSFS_GPIO_DIR  "/gpio%d/direction", gpio);

    fileDescriptor = open(commandBuffer, O_WRONLY);
    if (fileDescriptor < 0) {
        spdlog::error( "gpioGetValue unable to open gpio {0}",gpio);
        return fileDescriptor;
    }

    if (out_flag) {
        if (write(fileDescriptor, "out", 4) != 4) {
            spdlog::error( "gpioGetValue unable to set direction on gpio {0}",gpio);
            return fileDescriptor ;
        }
    }
    else {
        if (write(fileDescriptor, "in", 3) != 3) {
            spdlog::error( "gpioGetValue unable to set direction on gpio {0}",gpio);
            return fileDescriptor ;
        }
    }
    close(fileDescriptor);

    return 0;
}

inline int gpioSetValue(unsigned int gpio, unsigned int value)
{
    int fileDescriptor;
    char commandBuffer[64];

    snprintf(commandBuffer, sizeof(commandBuffer), SYSFS_GPIO_DIR "/gpio%d/value", gpio);

    fileDescriptor = open(commandBuffer, O_WRONLY);
    if (fileDescriptor < 0) {
        spdlog::error( "gpioGetValue unable to open gpio {0}",gpio);
        return fileDescriptor;
    }

    if (value) {
        if (write(fileDescriptor, "1", 2) != 2) {
            spdlog::error( "gpioGetValue unable to write gpio {0}",gpio);
            return fileDescriptor ;
        }
    }
    else {
        if (write(fileDescriptor, "0", 2) != 2) {
            spdlog::error( "gpioGetValue unable to write gpio {0}",gpio);
            return fileDescriptor ;
        }
    }

//     if (value) {
//     system("echo 1 > /sys/class/gpio/gpio388/value");
//     }else{
//       system("echo 0 > /sys/class/gpio/gpio388/value");
//     }

    close(fileDescriptor);
    return 0;


}

inline int gpioGetValue(unsigned int gpio, unsigned int *value)
{
    int fileDescriptor;
    char commandBuffer[64];
    char ch;

    snprintf(commandBuffer, sizeof(commandBuffer), SYSFS_GPIO_DIR "/gpio%d/value", gpio);

    fileDescriptor = open(commandBuffer, O_RDONLY);
    if (fileDescriptor < 0) {
        spdlog::error( "gpioGetValue unable to open gpio {0}",gpio);
        return fileDescriptor;
    }

    if (read(fileDescriptor, &ch, 1) != 1) {
        spdlog::error( "gpioGetValue unable to read gpio {0}",gpio);
        return fileDescriptor ;
     }

    if (ch != '0') {
        *value = 1;
    } else {
        *value = 0;
    }

    close(fileDescriptor);
    return 0;

}

}

#endif