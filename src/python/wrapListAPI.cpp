//
// Copyright 2016 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#include <pxr/usdLux/listAPI.h>
#include <pxr/usd/schemaBase.h>

#include <pxr/sdf/primSpec.h>

#include <pxr/usd/pyConversions.h>
#include <pxr/tf/pyAnnotatedBoolResult.h>
#include <pxr/tf/pyContainerConversions.h>
#include <pxr/tf/pyResultConversions.h>
#include <pxr/tf/pyUtils.h>
#include <pxr/tf/wrapTypeHelpers.h>

#include <pxr/boost/python.hpp>

#include <string>

USDLUX_NAMESPACE_USING_DIRECTIVE

using namespace pxr_boost::python;

namespace {

#define WRAP_CUSTOM                                                     \
    template <class Cls> static void _CustomWrapCode(Cls &_class)

// fwd decl.
WRAP_CUSTOM;

        
static UsdAttribute
_CreateLightListCacheBehaviorAttr(UsdLuxListAPI &self,
                                      object defaultVal, bool writeSparsely) {
    return self.CreateLightListCacheBehaviorAttr(
        UsdPythonToSdfType(defaultVal, SdfValueTypeNames->Token), writeSparsely);
}

static std::string
_Repr(const UsdLuxListAPI &self)
{
    std::string primRepr = TfPyRepr(self.GetPrim());
    return TfStringPrintf(
        "UsdLux.ListAPI(%s)",
        primRepr.c_str());
}

struct UsdLuxListAPI_CanApplyResult : 
    public TfPyAnnotatedBoolResult<std::string>
{
    UsdLuxListAPI_CanApplyResult(bool val, std::string const &msg) :
        TfPyAnnotatedBoolResult<std::string>(val, msg) {}
};

static UsdLuxListAPI_CanApplyResult
_WrapCanApply(const UsdPrim& prim)
{
    std::string whyNot;
    bool result = UsdLuxListAPI::CanApply(prim, &whyNot);
    return UsdLuxListAPI_CanApplyResult(result, whyNot);
}

} // anonymous namespace

void wrapUsdLuxListAPI()
{
    typedef UsdLuxListAPI This;

    UsdLuxListAPI_CanApplyResult::Wrap<UsdLuxListAPI_CanApplyResult>(
        "_CanApplyResult", "whyNot");

    class_<This, bases<UsdAPISchemaBase> >
        cls("ListAPI");

    cls
        .def(init<UsdPrim>(arg("prim")))
        .def(init<UsdSchemaBase const&>(arg("schemaObj")))
        .def(TfTypePythonClass())

        .def("Get", &This::Get, (arg("stage"), arg("path")))
        .staticmethod("Get")

        .def("CanApply", &_WrapCanApply, (arg("prim")))
        .staticmethod("CanApply")

        .def("Apply", &This::Apply, (arg("prim")))
        .staticmethod("Apply")

        .def("GetSchemaAttributeNames",
             &This::GetSchemaAttributeNames,
             arg("includeInherited")=true,
             return_value_policy<TfPySequenceToList>())
        .staticmethod("GetSchemaAttributeNames")

        .def("_GetStaticTfType", (TfType const &(*)()) TfType::Find<This>,
             return_value_policy<return_by_value>())
        .staticmethod("_GetStaticTfType")

        .def(!self)

        
        .def("GetLightListCacheBehaviorAttr",
             &This::GetLightListCacheBehaviorAttr)
        .def("CreateLightListCacheBehaviorAttr",
             &_CreateLightListCacheBehaviorAttr,
             (arg("defaultValue")=object(),
              arg("writeSparsely")=false))

        
        .def("GetLightListRel",
             &This::GetLightListRel)
        .def("CreateLightListRel",
             &This::CreateLightListRel)
        .def("__repr__", ::_Repr)
    ;

    _CustomWrapCode(cls);
}

// ===================================================================== //
// Feel free to add custom code below this line, it will be preserved by 
// the code generator.  The entry point for your custom code should look
// minimally like the following:
//
// WRAP_CUSTOM {
//     _class
//         .def("MyCustomMethod", ...)
//     ;
// }
//
// Of course any other ancillary or support code may be provided.
// 
// Just remember to wrap code in the appropriate delimiters:
// 'namespace {', '}'.
//
// ===================================================================== //
// --(BEGIN CUSTOM CODE)--

#include <pxr/usd/primRange.h>
#include <pxr/tf/pyEnum.h>

namespace {

WRAP_CUSTOM {
    _class
        .def("ComputeLightList", &UsdLuxListAPI::ComputeLightList)
        .def("StoreLightList", &UsdLuxListAPI::StoreLightList)
        .def("InvalidateLightList", &UsdLuxListAPI::InvalidateLightList)
//        .def("IsLightListValid", &UsdLuxListAPI::IsLightListValid)
        ;

    scope s = _class;
    TfPyWrapEnum<UsdLuxListAPI::ComputeMode>();
}

}
