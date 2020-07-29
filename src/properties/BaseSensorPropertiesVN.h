//===========================================================================//
//
// Copyright (C) 2020 LP-Research Inc.
//
// This file is part of OpenZen, under the MIT License.
// See https://bitbucket.org/lpresearch/openzen/src/master/LICENSE for details
// SPDX-License-Identifier: MIT
//
//===========================================================================//

#ifndef ZEN_SENSOR_PROPERTIES_BASESENSORPROPERTIESVN_H_
#define ZEN_SENSOR_PROPERTIES_BASESENSORPROPERTIESVN_H_

#include "InternalTypes.h"
#include "ZenTypes.h"

#include <array>
#include <optional>

#define GET_OR_VN(x) isGetter ? (x) : EDevicePropertyVN::Ack
#define SET_OR_VN(x) isGetter ? EDevicePropertyVN::Ack : (x)
#define GET_SET_VN(x, y) isGetter ? (x) : (y)

namespace zen
{
    namespace base::vn
    {
        namespace internal
        {
            constexpr std::optional<EDevicePropertyInternal> map(uint16_t function)
            {
                if (function <= static_cast<uint16_t>(EDevicePropertyInternal::Nack))
                    return static_cast<EDevicePropertyInternal>(function);

                return {};
            }
        }

        constexpr EDevicePropertyVN mapCommand(ZenProperty_t command)
        {
            switch (command)
            {
            case ZenSensorProperty_RestoreFactorySettings:
                return EDevicePropertyVN::ResetSensor;

            default:
                return EDevicePropertyVN::Ack;
            }
        }

        constexpr EDevicePropertyVN map(ZenProperty_t property, bool isGetter)
        {
            switch (property)
            {
            case ZenSensorProperty_DeviceName:
                return GET_OR_VN(EDevicePropertyVN::GetFirmwareVersion);

            case ZenSensorProperty_FirmwareInfo:
                return GET_OR_VN(EDevicePropertyVN::GetFirmwareVersion);

            case ZenSensorProperty_FirmwareVersion:
                return GET_OR_VN(EDevicePropertyVN::GetFirmwareVersion);

            case ZenSensorProperty_HardwareVersion:
                return GET_OR_VN(EDevicePropertyVN::GetHardwareVersion);

            case ZenSensorProperty_SerialNumber:
                return GET_OR_VN(EDevicePropertyVN::GetSerialNumber);

            case ZenSensorProperty_SensorModel:
                return GET_OR_VN(EDevicePropertyVN::GetFirmwareVersion);

            default:
                return EDevicePropertyVN::Ack;
            }
        }
    }
}

#endif