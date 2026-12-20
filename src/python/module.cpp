//
// Copyright 2017 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#include <pxr/usdLux/pxr.h>
#include <pxr/usdLux/blackbody.h>
#include <pxr/tf/pyModule.h>
#include <pxr/boost/python/def.hpp>

USDLUX_NAMESPACE_USING_DIRECTIVE

TF_WRAP_MODULE
{
    pxr_boost::python::def("BlackbodyTemperatureAsRgb",
                       UsdLuxBlackbodyTemperatureAsRgb);

    // Generated Schema classes.  Do not remove or edit the following line.
    #include "generatedSchema.module.h"
}
