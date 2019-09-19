#include "io/interfaces/BleInterface.h"

#include "io/systems/BleSystem.h"

namespace zen
{
    BleInterface::BleInterface(IIoDataSubscriber& subscriber, std::unique_ptr<BleDeviceHandler> handler) noexcept
        : IIoInterface(subscriber)
        , m_handler(std::move(handler))
        , m_terminate(false)
        , m_ioReader(&BleInterface::run, this)
    {}

    BleInterface::~BleInterface()
    {
        m_terminate = true;
        m_handler.reset();
        m_ioReader.join();
    }

    ZenError BleInterface::send(gsl::span<const std::byte> data) noexcept
    {
        if (auto error = m_handler->send(data))
            return error;

        return ZenError_None;
    }

    std::string_view BleInterface::type() const noexcept
    {
        return BleSystem::KEY;
    }

    bool BleInterface::equals(const ZenSensorDesc& desc) const noexcept
    {
        if (std::string_view(BleSystem::KEY) != desc.ioType)
            return false;

        return m_handler->equals(desc.identifier);
    }

    int BleInterface::run()
    {
        while (!m_terminate)
        {
            // This is the only place where we read asynchronously, so no need to check the expected
            auto future = m_handler->readAsync();
            future->wait();

            try
            {
                auto buffer = future->get();
                if (buffer.has_value())
                {
                    if (auto error = publishReceivedData(*buffer))
                        return error;
                }
                else
                {
                    if (buffer.error() == ZenError_Io_NotInitialized)
                    {
                        // [TODO] Try to reconnect
                    }
                    return buffer.error();
                }
            }
            catch (...)
            {
                return ZenError_Unknown;
            }
        }

        return ZenError_None;
    }
}
