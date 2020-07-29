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
            const auto get_or = [isGetter](EDevicePropertyVN prop) {
                return isGetter ? prop : EDevicePropertyVN::Ack;
            };

            switch (property)
            {
            case ZenSensorProperty_DeviceName:
                return get_or(EDevicePropertyVN::GetFirmwareVersion);

            case ZenSensorProperty_FirmwareInfo:
                return get_or(EDevicePropertyVN::GetFirmwareVersion);

            case ZenSensorProperty_FirmwareVersion:
                return get_or(EDevicePropertyVN::GetFirmwareVersion);

            case ZenSensorProperty_HardwareVersion:
                return get_or(EDevicePropertyVN::GetHardwareVersion);

            case ZenSensorProperty_SerialNumber:
                return get_or(EDevicePropertyVN::GetSerialNumber);

            case ZenSensorProperty_SensorModel:
                return get_or(EDevicePropertyVN::GetFirmwareVersion);

            default:
                return EDevicePropertyVN::Ack;
            }
        }
    }
}

#endif