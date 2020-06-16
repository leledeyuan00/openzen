//===========================================================================//
//
// Copyright (C) 2020 LP-Research Inc.
//
// This file is part of OpenZen, under the MIT License.
// See https://bitbucket.org/lpresearch/openzen/src/master/LICENSE for details
// SPDX-License-Identifier: MIT
//
//===========================================================================//

#ifndef ZEN_IO_SYSTEMS_LINUX_LINUXDEVICESYSTEM_H_
#define ZEN_IO_SYSTEMS_LINUX_LINUXDEVICESYSTEM_H_

#include "io/IIoSystem.h"

namespace zen
{
    /*
    The Linux device system uses the POSIX Asynchronous IO interface
    to read from a virtual com port device. If an LPMS sensor gets connected,
    the linux cp210x will map the USB device to a file in /dev/ttyUSB
    which is opened by this sub-system.

    For regular users to be able to open this virtual file, they need to be
    a member of the tty group. Add a user with the following command:

    sudo usermod -a -G tty <user name>

    There are three types of idenfitiers which can be provdided to this io system:

    1) SiLabs serial name like "IG1000011"

    The io system will search for a SiLab device with this serial name and connect
    to the device file (like /dev/ttyUSB0). This is the recommended way because the
    name of the device file can change depending in which order sensors are
    plugged in.

    2) Serial file name like "/dev/ttyUSB0"

    Connects directly to an serial device

    3) Serial file name with Gpio half-duplex configuration "/dev/ttyUSB0:433:1000"

    Connects via a serial file and uses half-duplex configuaration. The second option is the number
    of a GPIO pin which will be set to 1 when data is send out. The third parameter is the time
    to wait in milliseconds before and after switching the GPIO pin.
    */
    class LinuxDeviceSystem final : public IIoSystem
    {
    public:
        constexpr static const char KEY[] = "LinuxDevice";

        bool available() override { return true; }

        ZenError listDevices(std::vector<ZenSensorDesc>& outDevices) override;

        nonstd::expected<std::unique_ptr<IIoInterface>, ZenSensorInitError> obtain(const ZenSensorDesc& desc, IIoDataSubscriber& subscriber) noexcept override;

        static nonstd::expected<std::vector<int32_t>, ZenError> supportedBaudRates() noexcept;
        static constexpr int32_t mapBaudRate(unsigned int baudRate) noexcept;
        static ZenError setBaudRateForFD(int fd, int speed) noexcept;

        uint32_t getDefaultBaudrate() override { return 921600; }
    };
}

#endif
