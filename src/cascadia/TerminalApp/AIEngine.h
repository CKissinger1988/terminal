// Copyright (c) Microsoft Corporation.
// Licensed under the MIT license.

#pragma once

#include <string>
#include <vector>
#include <pplawait.h>

namespace winrt::TerminalApp::implementation
{
    struct AIEngine
    {
        virtual ~AIEngine() = default;
        virtual winrt::Windows::Foundation::IAsyncOperation<winrt::hstring> Query(winrt::hstring prompt) = 0;
    };

    struct MockEngine : AIEngine
    {
        winrt::Windows::Foundation::IAsyncOperation<winrt::hstring> Query(winrt::hstring prompt) override;
    };

    struct TGPTEngine : AIEngine
    {
        winrt::Windows::Foundation::IAsyncOperation<winrt::hstring> Query(winrt::hstring prompt) override;
    };

    struct GeminiEngine : AIEngine
    {
        winrt::Windows::Foundation::IAsyncOperation<winrt::hstring> Query(winrt::hstring prompt) override;
    };
}
