//===========================================================================//
//
// Copyright (C) 2020 LP-Research Inc.
//
// This file is part of OpenZen, under the MIT License.
// See https://bitbucket.org/lpresearch/openzen/src/master/LICENSE for details
// SPDX-License-Identifier: MIT
//
//===========================================================================//

#ifndef ZEN_PROPERTIES_IMUSENSORPROPERTIESVN_H_
#define ZEN_PROPERTIES_IMUSENSORPROPERTIESVN_H_

#include <array>
#include <cstring>
#include <utility>

#include "InternalTypes.h"
#include "ZenTypes.h"

namespace zen
{
    namespace imu::vn
    {
        constexpr EDevicePropertyVN mapCommand(ZenProperty_t command)
        {
            switch (command)
            {
                /* case ZenImuProperty_PollSensorData:
                    return EDevicePropertyVN::GetRawSensorData; */

            case ZenImuProperty_CalibrateGyro:
                return EDevicePropertyVN::ResetBias;

            case ZenImuProperty_ResetOrientationOffset:
                return EDevicePropertyVN::ResetHeading;

            case ZenImuProperty_ResetImu:
                return EDevicePropertyVN::ResetSensor;

            default:
                return EDevicePropertyVN::Ack;
            }
        }

        constexpr EDevicePropertyVN map(ZenProperty_t property, bool isGetter)
        {
            const auto set_or = [isGetter](EDevicePropertyVN prop) {
                return isGetter ? EDevicePropertyVN::Ack : prop;
            };
            const auto get_set = [isGetter](EDevicePropertyVN x, EDevicePropertyVN y) {
                return isGetter ? x : y;
            };

            switch (property)
            {
            case ZenImuProperty_SamplingRate:
                return get_set(EDevicePropertyVN::GetStreamFreq,EDevicePropertyVN::SetStreamFreq);

            case ZenImuProperty_UartBaudRate:
                return get_set(EDevicePropertyVN::GetUartBaudrate, EDevicePropertyVN::SetUartBaudrate);

            case ZenImuProperty_OutputRange:
                return get_set(EDevicePropertyVN::Set180Output, EDevicePropertyVN::Set360Output);

            case ZenImuProperty_LED:
                return get_set(EDevicePropertyVN::EnableLed, EDevicePropertyVN::DisableLed);

            case ZenImuProperty_StreamData:
                return get_set(EDevicePropertyVN::GetSensorData, EDevicePropertyVN::Ack);

            case ZenImuProperty_PollSensorData:
                return get_set(EDevicePropertyVN::GetSensorData, EDevicePropertyVN::Ack);

            case ZenImuProperty_Config:
                return get_set(EDevicePropertyVN::GetConfig, EDevicePropertyVN::Ack);

            case ZenImuProperty_Status:
                return get_set(EDevicePropertyVN::GetStatus, EDevicePropertyVN::Ack);

            default:
                return EDevicePropertyVN::Ack;
            }
        }

        inline std::pair<ZenError, size_t> supportedSamplingRates(gsl::span<int32_t> buffer)
        {
            // this list is directly from the NAV2 documentation
            constexpr std::array<int32_t, 6> supported{ 10, 25, 50, 100 };

            if (static_cast<size_t>(buffer.size()) < supported.size())
                return std::make_pair(ZenError_BufferTooSmall, supported.size());

            if (buffer.data() == nullptr)
                return std::make_pair(ZenError_IsNull, supported.size());

            std::copy(supported.cbegin(), supported.cend(), buffer.begin());
            return std::make_pair(ZenError_None, supported.size());
        }

        constexpr uint32_t roundSamplingRate(int32_t value)
        {
            if (value <= 10)
                return 10;
            else if (value <= 25)
                return 25;
            else if (value <= 50)
                return 50;
            else
                return 100;
        }
    }
}

#endif