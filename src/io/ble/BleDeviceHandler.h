#ifndef ZEN_IO_BLE_BLEDEVICEHANDLER_H_
#define ZEN_IO_BLE_BLEDEVICEHANDLER_H_

#include <atomic>
#include <future>
#include <optional>
#include <string>

#include <gsl/span>

#include "qlowenergycontroller.h"
#include "qthread.h"

#include "nonstd/expected.hpp"

#include "ZenTypes.h"
#include "utility/Ownership.h"
#include "utility/LockingQueue.h"
#include "utility/ThreadFence.h"

namespace zen
{
    class BleDeviceHandler : public QThread
    {
        Q_OBJECT

        using async_read_value_t = nonstd::expected<std::vector<std::byte>, ZenError>;

    public:
        BleDeviceHandler(std::string_view address);
        ~BleDeviceHandler();

        BleDeviceHandler(BleDeviceHandler&&) = default;

        ZenSensorInitError initialize();

        nonstd::expected<std::future<async_read_value_t>, ZenAsyncStatus> readAsync() noexcept;

        ZenError send(gsl::span<const std::byte> data);

        bool equals(std::string_view address) const;

    private slots:
        void serviceDiscovered(const QBluetoothUuid& service);
        void serviceStateChanged(QLowEnergyService::ServiceState state);

        void receiveData(const QLowEnergyCharacteristic& info, const QByteArray& value);
        void descriptorWritten(const QLowEnergyDescriptor& info, const QByteArray& value);

    private:
        void reset();
        void run() override;

        QBluetoothAddress m_address;
        std::unique_ptr<QLowEnergyController> m_controller;

        std::unique_ptr<QLowEnergyCharacteristic> m_characteristic;
        std::unique_ptr<QLowEnergyDescriptor> m_configDescriptor;
        std::unique_ptr<QLowEnergyService> m_service;

        Owner<std::vector<std::byte>> m_buffer;
        Owner<std::optional<std::promise<async_read_value_t>>> m_promise;

        ThreadFence m_fence;
        std::atomic_bool m_connected;
        ZenSensorInitError m_initError;
    };
}

#endif
