//===========================================================================//
//
// Copyright (C) 2020 LP-Research Inc.
//
// This file is part of OpenZen, under the MIT License.
// See https://bitbucket.org/lpresearch/openzen/src/master/LICENSE for details
// SPDX-License-Identifier: MIT
//
//===========================================================================//

#include "io/interfaces/posix/PosixDeviceInterface.h"
#include "utility/Finally.h"
#include <cstring>
#include <sys/errno.h>
#include <sys/ioctl.h>
#ifdef __APPLE__
#include <IOKit/serial/ioss.h>
#endif
#include <termios.h>
#include <unistd.h>
#include "spdlog/spdlog.h"
#include <thread>
#include <atomic>
#include <array>

namespace zen
{
    PosixDeviceInterfaceImpl::PosixDeviceInterfaceImpl(IIoDataSubscriber& subscriber, std::string_view identifier, int fdRead, int fdWrite) noexcept
        : IIoInterface(subscriber)
        , m_identifier(identifier)
        , m_terminate(false)
        , m_fdRead(fdRead)
        , m_fdWrite(fdWrite)
    {
    }

    PosixDeviceInterfaceImpl::~PosixDeviceInterfaceImpl()
    {
        m_terminate = true;
        if (m_pollingThread.joinable())
            m_pollingThread.join();
        ::close(m_fdRead);
        ::close(m_fdWrite);
    }

    ZenError PosixDeviceInterfaceImpl::send(gsl::span<const std::byte> data) noexcept
    {
        const auto res = ::write(m_fdWrite, data.data(), data.size());
        if (res == -1)
            return ZenError_Io_SendFailed;
        if (res != data.size())
            return ZenError_Io_SendFailed;
        return ZenError_None;
    }

    bool PosixDeviceInterfaceImpl::equals(const ZenSensorDesc& desc) const noexcept
    {
        if (type() != desc.ioType)
            return false;
        if (desc.name != m_identifier)
            return false;
        return true;
    }

    void PosixDeviceInterfaceImpl::pollingThreadFunc()
    {
        std::array<std::byte, 256> buffer1, buffer2;
        std::array<std::byte, 256>* currentBuffer = &buffer1;
        std::array<std::byte, 256>* lastBuffer = &buffer2;

        while (!m_terminate)
        {
            ssize_t nBytesReceived = ::read(m_fdRead, currentBuffer->data(), currentBuffer->size());
            if (nBytesReceived == -1)
            {
                spdlog::error("Error reading from device: {}", std::strerror(errno));
                return;
            }

            // Process received data (if any)
            if (nBytesReceived > 0)
            {
                if (auto error = publishReceivedData(gsl::make_span(currentBuffer->data(), nBytesReceived)))
                {
                    spdlog::error("Error processing received data: {}", fmt::underlying(error));
                    return;
                }
            }

            // Swap buffers
            std::swap(currentBuffer, lastBuffer);
        }
    }

    int PosixDeviceInterfaceImpl::run()
    {
        m_pollingThread = std::thread(&PosixDeviceInterfaceImpl::pollingThreadFunc, this);
        m_pollingThread.join();
        return ZenError_None;
    }
}
