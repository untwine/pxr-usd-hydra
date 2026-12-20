//
// Copyright 2018 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#ifndef PXR_USD_USD_HYDRA_DISCOVERY_PLUGIN_H
#define PXR_USD_USD_HYDRA_DISCOVERY_PLUGIN_H

#include <pxr/usdHydra/pxr.h>
#include <pxr/usdHydra/api.h>
#include <pxr/tf/token.h>

#include <pxr/sdr/declare.h>
#include <pxr/sdr/discoveryPlugin.h>
#include <pxr/sdr/parserPlugin.h>

USDHYDRA_NAMESPACE_OPEN_SCOPE

class UsdHydraDiscoveryPlugin : public SdrDiscoveryPlugin {
public:
    UsdHydraDiscoveryPlugin() = default;

    ~UsdHydraDiscoveryPlugin() override = default;
    
    virtual SdrShaderNodeDiscoveryResultVec DiscoverShaderNodes(const Context &context) 
        override;

    virtual const SdrStringVec& GetSearchURIs() const override;
};

USDHYDRA_NAMESPACE_CLOSE_SCOPE

#endif // PXR_USD_USD_HYDRA_DISCOVERY_PLUGIN_H
