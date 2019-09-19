#include "io/ble/BleDeviceHandler.h"

#include <iostream>

namespace zen
{
    static const char ZEN_SENSOR_UUID[] = "{0bd51666-e7cb-469b-8e4d-2742f1ba77cc}";
    static const char ZEN_IMUDATA_UUID[] = "{e7add780-b042-4876-aae1-112855353cc1}";

    BleDeviceHandler::BleDeviceHandler(std::string_view address)
        : m_address(QString::fromLocal8Bit(address.data(), static_cast<int>(address.size())))
        , m_connected(false)
        , m_initError(ZenSensorInitError_None)
    {
        moveToThread(this);
    }

    BleDeviceHandler::~BleDeviceHandler()
    {
        // start();
        // if (m_service && m_configDescriptor->isValid() && m_configDescriptor->value() == QByteArray::fromHex("0100"))
        //     m_service->writeDescriptor(*m_configDescriptor, QByteArray::fromHex("0000"));

        // m_controller->disconnectFromDevice();

        // quit();
        // wait();
    }

    ZenSensorInitError BleDeviceHandler::initialize()
    {
        std::cout << "Sensor UUID: " << QUuid(ZEN_SENSOR_UUID).toString().toStdString() << std::endl;
        std::cout << "IMU UUID: " << QUuid(ZEN_IMUDATA_UUID).toString().toStdString() << std::endl;
        start();
        if (m_fence.waitFor(std::chrono::milliseconds(5000)))
        {
            const auto result = m_initError;
            m_controller->disconnectFromDevice();
            reset();
            return result;
        }

        return ZenSensorInitError_ConnectFailed;
    }

    void BleDeviceHandler::run()
    {
        m_controller = std::make_unique<QLowEnergyController>(m_address);
        m_characteristic = std::make_unique<QLowEnergyCharacteristic>();
        m_configDescriptor = std::make_unique<QLowEnergyDescriptor>();

        connect(m_controller.get(), &QLowEnergyController::connected, this, [this]() {
            std::cout << "Connected" << std::endl;
            m_controller->discoverServices();
        }, Qt::DirectConnection);

        connect(m_controller.get(), QOverload<QLowEnergyController::Error>::of(&QLowEnergyController::error), this, [this]() {
            if (!m_service)
            {
                std::cout << "Error!" << std::endl;
                m_initError = ZenSensorInitError_ConnectFailed;
                m_fence.terminate();
            } else {
                std::cout << "Error while service!" << std::endl;
            }
        }, Qt::DirectConnection);

        connect(m_controller.get(), &QLowEnergyController::disconnected, this, [this]() {
            std::cout << "Disconnected" << std::endl;
            m_connected = false;
        }, Qt::DirectConnection);

        connect(m_controller.get(), &QLowEnergyController::serviceDiscovered, this, &BleDeviceHandler::serviceDiscovered, Qt::DirectConnection);

        connect(m_controller.get(), &QLowEnergyController::discoveryFinished, this, [this]() {
            std::cout << "Discovery finished" << std::endl;
            if (!m_service)
            {
                m_initError = ZenSensorInitError_ConnectFailed;
                m_fence.terminate();
            }
        }, Qt::DirectConnection);

        m_controller->connectToDevice();
        exec();

        m_configDescriptor.reset();
        m_characteristic.reset();
        m_controller.reset();
        std::cout << "End of exec" << std::endl;
    }

    nonstd::expected<std::future<BleDeviceHandler::async_read_value_t>, ZenAsyncStatus> BleDeviceHandler::readAsync() noexcept
    {
        auto optPromise = m_promise.borrow();
        if (optPromise->has_value())
            return nonstd::make_unexpected(ZenAsync_ThreadBusy);

        std::promise<async_read_value_t> promise;
        auto future = promise.get_future();

        auto buffer = m_buffer.borrow();
        if (!buffer->empty())
            promise.set_value(std::move(*buffer));
        else
            optPromise->emplace(std::move(promise));

        return std::move(future);
    }

    ZenError BleDeviceHandler::send(gsl::span<const std::byte> data)
    {
        if (!m_service)
            return ZenError_Io_NotInitialized;

        const auto nFullFrames = data.size() / 20;
        const int remainder = data.size() % 20;

        auto it = data.data();
        QByteArray newValue;
        for (auto i = 0; i < nFullFrames; ++i, it += 8)
        {
            newValue = QByteArray::fromRawData(reinterpret_cast<const char*>(it), 20);
            m_service->writeCharacteristic(*m_characteristic, newValue, QLowEnergyService::WriteWithoutResponse);
        }

        if (remainder > 0)
        {
            newValue = QByteArray::fromRawData(reinterpret_cast<const char*>(it), remainder);
            m_service->writeCharacteristic(*m_characteristic, newValue, QLowEnergyService::WriteWithoutResponse);
        }

        return ZenError_None;
    }

    bool BleDeviceHandler::equals(std::string_view address) const
    {
        return m_controller->remoteAddress().toString().toStdString() == address;
    }

    void BleDeviceHandler::serviceDiscovered(const QBluetoothUuid& service)
    {
        std::cout << "Service discovered" << std::endl;
        if (m_service)
            return;
        std::cout << "Comparing service: ";

        std::cout << service.toString().toStdString() << std::endl;

        if (service == QUuid(reinterpret_cast<const char*>(ZEN_SENSOR_UUID)))
        {
            m_service.reset(m_controller->createServiceObject(service));

            if (m_service)
            {
                std::cout << "Created service" << std::endl;
                connect(m_service.get(), &QLowEnergyService::stateChanged, this, &BleDeviceHandler::serviceStateChanged, Qt::DirectConnection);
                connect(m_service.get(), &QLowEnergyService::characteristicChanged, this, &BleDeviceHandler::receiveData, Qt::DirectConnection);
                connect(m_service.get(), &QLowEnergyService::descriptorWritten, this, &BleDeviceHandler::descriptorWritten, Qt::DirectConnection);
                m_service->discoverDetails();
            }
        }
    }

    void BleDeviceHandler::serviceStateChanged(QLowEnergyService::ServiceState state)
    {
        std::cout << "Service State Changed" << std::endl;
        for (auto charac : m_service->characteristics()) {
            std::cout << charac.uuid().toString().toStdString() << std::endl;
        }

        if (state != QLowEnergyService::ServiceDiscovered)
        {
            std::cout << "Not Service Discovered" << std::endl;

            *m_characteristic = m_service->characteristic(QUuid(reinterpret_cast<const char*>(ZEN_IMUDATA_UUID)));
            if (m_characteristic->isValid())
            {
                std::cout << "Valid characteristic" << std::endl;
                // [XXX] Notifications instead of indications. Was there a reason why we were using indications?
                *m_configDescriptor = m_characteristic->descriptor(QBluetoothUuid::ClientCharacteristicConfiguration);
                if (m_configDescriptor->isValid())
                {
                    std::cout << "Valid config desc" << std::endl;
                    m_service->writeDescriptor(*m_configDescriptor, QByteArray::fromHex("0100"));
                    m_connected = true;
                    m_fence.terminate();
                    return;
                }
            }

            m_initError = ZenSensorInitError_InvalidAddress;
            m_fence.terminate();
        }
    }

    void BleDeviceHandler::receiveData(const QLowEnergyCharacteristic& info, const QByteArray& data)
    {
        if (info.uuid() != QUuid(reinterpret_cast<const char*>(ZEN_IMUDATA_UUID)))
            return;

        std::cout << "Received data" << std::endl;

        auto promise = m_promise.borrow();
        auto buffer = m_buffer.borrow();
        buffer->insert(buffer->end(), reinterpret_cast<const std::byte*>(data.begin()), reinterpret_cast<const std::byte*>(data.end()));

        if (promise->has_value())
        {
            promise->value().set_value(std::move(*buffer));
            promise->reset();
        }
    }

    void BleDeviceHandler::descriptorWritten(const QLowEnergyDescriptor& info, const QByteArray& value)
    {
        if (!info.isValid())
            return;
        std::cout << "Descriptor written" << std::endl;

        if (info == *m_configDescriptor && value == QByteArray::fromHex("0000"))
        {
            // Disable notifications
            m_controller->disconnectFromDevice();
            m_service.reset();
        }
    }

    void BleDeviceHandler::reset()
    {
        m_initError = ZenSensorInitError_None;
        m_fence.reset();
    }
}
