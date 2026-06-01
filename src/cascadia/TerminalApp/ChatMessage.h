// Copyright (c) Microsoft Corporation.
// Licensed under the MIT license.

#pragma once

#include "ChatMessage.g.h"

namespace winrt::TerminalApp::implementation
{
    struct ChatMessage : ChatMessageT<ChatMessage>
    {
        ChatMessage(hstring author, hstring content) : _author(author), _content(content) {}
        hstring Author() { return _author; }
        hstring Content() { return _content; }
        winrt::event_token PropertyChanged(Windows::UI::Xaml::Data::PropertyChangedEventHandler const& value) { return _propertyChanged.add(value); }
        void PropertyChanged(winrt::event_token const& token) { _propertyChanged.remove(token); }

    private:
        hstring _author;
        hstring _content;
        winrt::event<Windows::UI::Xaml::Data::PropertyChangedEventHandler> _propertyChanged;
    };
}

namespace winrt::TerminalApp::factory_implementation
{
    struct ChatMessage : ChatMessageT<ChatMessage, implementation::ChatMessage>
    {
    };
}
