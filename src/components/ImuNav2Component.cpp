//===========================================================================//
//
// Copyright (C) 2020 LP-Research Inc.
//
// This file is part of OpenZen, under the MIT License.
// See https://bitbucket.org/lpresearch/openzen/src/master/LICENSE for details
// SPDX-License-Identifier: MIT
//
//===========================================================================//

#include "components/ImuNav2Component.h"

#define _USE_MATH_DEFINES
#include <math.h>
#include <string>
#include <iostream>

#include "ZenTypesHelpers.h"
#include "SensorManager.h"
#include "properties/ImuSensorPropertiesV0.h"

namespace zen
{
    namespace
    {
        float parseFloat32(gsl::span<const std::byte>& data) noexcept
        {
            const int32_t temp = ((int32_t(data[3]) * 256 + int32_t(data[2])) * 256 + int32_t(data[1])) * 256 + int32_t(data[0]);
            data = data.subspan(sizeof(int32_t));
            float result;
            std::memcpy(&result, &temp, sizeof(int32_t));
            return result;
        }

        int16_t parseInt16(gsl::span<const std::byte>& data) noexcept
        {
            const int16_t temp = int16_t(data[1]) * 256 + int16_t(data[0]);
            data = data.subspan(sizeof(int16_t));
            int16_t result;
            std::memcpy(&result, &temp, sizeof(int16_t));
            return result;
        }

        template<typename T>
        void DivideByScaleFactor(T* value, int factor, uint8_t len)
        {
            for (uint8_t i = 0; i < len; value++, i++) {
                *value /= factor;
            }
        }

        template<typename T1, typename T2>
        void yawToQuat(T1 yaw,T2* quat) {
            yaw = yaw * 3.14159 / 180.0;
            *quat = cos(yaw / 2.0f);
            *(quat + 1) = 0.0f;
            *(quat + 2) = 0.0f;
            *(quat + 3) = sin(yaw / 2.0f);
        }
    }

    ImuNav2Component::ImuNav2Component(std::unique_ptr<ISensorProperties> properties, SyncedModbusCommunicator& communicator, unsigned int) noexcept
        : SensorComponent(std::move(properties))
        , m_cache{}
        , m_communicator(communicator)
    {}

    nonstd::expected<bool, ZenError> ImuNav2Component::readScalarIfAvailable(ZenProperty_t checkProperty, gsl::span<const std::byte>& data, float* targetArray) const {
        auto enabled = m_properties->getBool(checkProperty);
        if (!enabled)
            return enabled;

        if (*enabled) {
            targetArray[0] = static_cast<float>(parseInt16(data));
        }

        return enabled;
    }

    nonstd::expected<bool, ZenError> ImuNav2Component::readVector3IfAvailable(ZenProperty_t checkProperty, gsl::span<const std::byte>& data, float* targetArray) const {
        auto enabled = m_properties->getBool(checkProperty);
        if (!enabled)
            return enabled;

        if (*enabled) {
            for (unsigned idx = 0; idx < 3; ++idx)
                targetArray[idx] = static_cast<float>(parseInt16(data));
        }

        return enabled;
    }

    nonstd::expected<bool, ZenError> ImuNav2Component::readVector4IfAvailable(ZenProperty_t checkProperty, gsl::span<const std::byte>& data, float* targetArray) const {
        auto enabled = m_properties->getBool(checkProperty);
        if (!enabled)
            return enabled;

        if (*enabled) {
            for (unsigned idx = 0; idx < 4; ++idx)
                targetArray[idx] = static_cast<float>(parseInt16(data));
        }

        return enabled;
    }


    ZenSensorInitError ImuNav2Component::init() noexcept
    {
        auto cache = m_cache.borrow();
        cache->samplingRate = 100;
        //if (auto result = m_properties->getInt32(ZenImuProperty_SamplingRate))
        //    cache->samplingRate = *result;
        //else
        //    return ZenSensorInitError_InvalidConfig;

        //m_properties->subscribeToPropertyChanges(ZenImuProperty_SamplingRate, [=](SensorPropertyValue value) {
        //    m_cache.borrow()->samplingRate = std::get<int32_t>(value);
        //});
        //{
        //    const auto result = m_properties->getArray(ZenImuProperty_AccAlignment, ZenPropertyType_Float, gsl::make_span(reinterpret_cast<std::byte*>(cache->accAlignMatrix.data), 9));
        //    if (result.first)
        //        return ZenSensorInitError_RetrieveFailed;
        //}
        //    
        //m_properties->subscribeToPropertyChanges(ZenImuProperty_AccAlignment, [=](SensorPropertyValue value) {
        //    const float* data = reinterpret_cast<const float*>(std::get<gsl::span<const std::byte>>(value).data());
        //    convertArrayToLpMatrix(data, &cache->accAlignMatrix);
        //});
        //{
        //    const auto result = m_properties->getArray(ZenImuProperty_GyrAlignment, ZenPropertyType_Float, gsl::make_span(reinterpret_cast<std::byte*>(cache->gyrAlignMatrix.data), 9));
        //    if (result.first)
        //        return ZenSensorInitError_RetrieveFailed;
        //}
        //m_properties->subscribeToPropertyChanges(ZenImuProperty_GyrAlignment, [=](SensorPropertyValue value) {
        //    const float* data = reinterpret_cast<const float*>(std::get<gsl::span<const std::byte>>(value).data());
        //    convertArrayToLpMatrix(data, &cache->gyrAlignMatrix);
        //});
        //{
        //    const auto result = m_properties->getArray(ZenImuProperty_MagSoftIronMatrix, ZenPropertyType_Float, gsl::make_span(reinterpret_cast<std::byte*>(cache->softIronMatrix.data), 9));
        //    if (result.first)
        //        return ZenSensorInitError_RetrieveFailed;
        //}
        //m_properties->subscribeToPropertyChanges(ZenImuProperty_MagSoftIronMatrix, [=](SensorPropertyValue value) {
        //    const float* data = reinterpret_cast<const float*>(std::get<gsl::span<const std::byte>>(value).data());
        //    convertArrayToLpMatrix(data, &cache->softIronMatrix);
        //});
        //{
        //    const auto result = m_properties->getArray(ZenImuProperty_AccBias, ZenPropertyType_Float, gsl::make_span(reinterpret_cast<std::byte*>(cache->accBias.data), 3));
        //    if (result.first)
        //        return ZenSensorInitError_RetrieveFailed;
        //}
        //m_properties->subscribeToPropertyChanges(ZenImuProperty_AccBias, [=](SensorPropertyValue value) {
        //    const float* data = reinterpret_cast<const float*>(std::get<gsl::span<const std::byte>>(value).data());
        //    std::copy(data, data + 3, cache->accBias.data);
        //});
        //
        //{
        //    const auto result = m_properties->getArray(ZenImuProperty_GyrBias, ZenPropertyType_Float, gsl::make_span(reinterpret_cast<std::byte*>(cache->gyrBias.data), 3));
        //    if (result.first)
        //        return ZenSensorInitError_RetrieveFailed;
        //}
        //m_properties->subscribeToPropertyChanges(ZenImuProperty_GyrBias, [=](SensorPropertyValue value) {
        //    const float* data = reinterpret_cast<const float*>(std::get<gsl::span<const std::byte>>(value).data());
        //    std::copy(data, data + 3, cache->gyrBias.data);
        //});
        //
        //{
        //    const auto result = m_properties->getArray(ZenImuProperty_MagHardIronOffset, ZenPropertyType_Float, gsl::make_span(reinterpret_cast<std::byte*>(cache->hardIronOffset.data), 3));
        //    if (result.first)
        //        return ZenSensorInitError_RetrieveFailed;
        //}
        //m_properties->subscribeToPropertyChanges(ZenImuProperty_MagHardIronOffset, [=](SensorPropertyValue value) {
        //    const float* data = reinterpret_cast<const float*>(std::get<gsl::span<const std::byte>>(value).data());
        //    std::copy(data, data + 3, cache->hardIronOffset.data);
        //});

        if (ZenError_None != m_properties->setBool(ZenImuProperty_StreamData, true))
            return ZenSensorInitError_RetrieveFailed;

        return ZenSensorInitError_None;
    }

    ZenError ImuNav2Component::processData(uint8_t function, gsl::span<const std::byte> data) noexcept
    {
        const auto property = static_cast<EDevicePropertyVN>(function);
        switch (property)
        {
        case EDevicePropertyVN::GetFirmwareVersion:
        case EDevicePropertyVN::GetHardwareVersion:
        case EDevicePropertyVN::GetSerialNumber:
        case EDevicePropertyVN::GetConfig:
        case EDevicePropertyVN::GetStatus:
        case EDevicePropertyVN::GetSensorData:
        case EDevicePropertyVN::GetStreamFreq:
        case EDevicePropertyVN::GetUartBaudrate:
            if (data.size() != sizeof(uint32_t))
                return ZenError_Io_MsgCorrupt;
            return m_communicator.publishResult(function, ZenError_None, *reinterpret_cast<const uint32_t*>(data.data()));
        default:
            return ZenError_Io_UnsupportedFunction;
        }
    }

    nonstd::expected<ZenEventData, ZenError> ImuNav2Component::processEventData(ZenEvent_t eventType, gsl::span<const std::byte> data) noexcept
    {
        switch (eventType)
        {
        case ZenImuEvent_Sample:
            return parseSensorData(data);
            break;

        default:
            return nonstd::make_unexpected(ZenError_UnsupportedEvent);
        }
    }

    nonstd::expected<ZenEventData, ZenError> ImuNav2Component::parseSensorData(gsl::span<const std::byte> data) const noexcept
    {
        // Any properties that are retrieved here should be cached locally, because it
        // will take too much time to retrieve from the sensor!
        ZenEventData eventData;
        ZenImuData& imuData = eventData.imuData;
        imuDataReset(imuData);

        const auto begin = data.begin();

        const auto size = data.size();
        if (std::distance(begin, data.begin() + sizeof(uint32_t)) > size)
            return nonstd::make_unexpected(ZenError_Io_MsgCorrupt);

        // Internal sampling rate is fixed to 100Hz
        imuData.timestamp = (double)*reinterpret_cast<const uint32_t*>(data.data()) / static_cast<float>(m_cache.borrow()->samplingRate);
        //data = data.subspan(sizeof(uint32_t));

        // to store sensor values which are not forwaded to the ImuData class for NAV2
        float unusedValue[3];

        if (auto enabled = readScalarIfAvailable(ZenImuProperty_OutputEuler, data, &imuData.r[2])) {
            zen::DivideByScaleFactor(imuData.r, 100, sizeof(imuData.r) / sizeof(imuData.r[0]));
        }
        else {
            return nonstd::make_unexpected(enabled.error());
        }

        if (auto enabled = readScalarIfAvailable(ZenImuProperty_OutputAngularVel, data, &imuData.w[2])) {
            zen::DivideByScaleFactor(imuData.w,50,sizeof(imuData.w)/sizeof(imuData.w[0]));
        }
        else {
            return nonstd::make_unexpected(enabled.error());
        }

        if (auto enabled = readVector3IfAvailable(ZenImuProperty_OutputRawAcc, data, &imuData.aRaw[0])) {
            zen::DivideByScaleFactor(imuData.aRaw, 1000, sizeof(imuData.aRaw) / sizeof(imuData.aRaw[0]));
        }
        else {
            return nonstd::make_unexpected(enabled.error());
        }

        yawToQuat(imuData.r[2],imuData.q);

        return eventData;
    }
}