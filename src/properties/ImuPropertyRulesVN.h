//===========================================================================//
//
// Copyright (C) 2020 LP-Research Inc.
//
// This file is part of OpenZen, under the MIT License.
// See https://bitbucket.org/lpresearch/openzen/src/master/LICENSE for details
// SPDX-License-Identifier: MIT
//
//===========================================================================//

#ifndef ZEN_PROPERTIES_IMUPROPERTYRULESVN_H_
#define ZEN_PROPERTIES_IMUPROPERTYRULESVN_H_

#include "ZenTypes.h"

namespace zen
{
    class ImuPropertyRulesVN
    {
    public:
        constexpr bool isArray(ZenProperty_t property) const
        {
            switch (property)
            {

            default:
                return false;
            }
        }

        constexpr bool isConstant(ZenProperty_t property) const
        {
            switch (property)
            {
            case ZenImuProperty_Config:                      //int32
            case ZenImuProperty_Status:                      //int32
                return true;

            default:
                return false;
            }
        }

        constexpr bool isExecutable(ZenProperty_t property) const
        {
            switch (property)
            {
            case ZenImuProperty_SamplingRate:                   //Set Stream Freq               int
            case ZenImuProperty_UartBaudRate:                   //Set Sensor Baudrate           int
            case ZenImuProperty_OutputRange:                    //                              bool    while Getter is true, function is Set180Output
            case ZenImuProperty_LED:                            //                              bool    while Getter is true, function is EnableLed
            case ZenImuProperty_CalibrateGyro:                  //Reset Bias                    void
            case ZenImuProperty_ResetOrientationOffset:         //Reset Heading Angle           void
            case ZenImuProperty_ResetImu:                       //Reset to factory defaults     void
                return true;

            default:
                return false;
            }
        }

        constexpr ZenPropertyType type(ZenProperty_t property) const
        {
            switch (property)
            {
            case ZenImuProperty_OutputRange:
            case ZenImuProperty_LED:
                return ZenPropertyType_Bool;

            case ZenImuProperty_Config:
            case ZenImuProperty_Status:
            case ZenImuProperty_SamplingRate:
            case ZenImuProperty_UartBaudRate:
                return ZenPropertyType_Int32;

            default:
                return ZenPropertyType_Invalid;
            }
        }
    };

}

#endif
