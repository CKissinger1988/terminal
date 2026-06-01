// Copyright (c) Microsoft Corporation.
// Licensed under the MIT license.

#pragma once

#include "AIChatPaneContent.g.h"
#include "ChatMessage.g.h"
#include "BasicPaneEvents.h"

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

    struct AIChatPaneContent : AIChatPaneContentT<AIChatPaneContent>, BasicPaneEvents
    {
    public:
        AIChatPaneContent();

#pragma region IPaneContent
        winrt::Windows::UI::Xaml::FrameworkElement GetRoot();
        void UpdateSettings(const winrt::Microsoft::Terminal::Settings::Model::CascadiaSettings&) {};
        winrt::Windows::Foundation::Size MinimumSize() { return { 100, 100 }; };
        void Focus(winrt::Windows::UI::Xaml::FocusState reason = winrt::Windows::UI::Xaml::FocusState::Programmatic);
        void Close();
        winrt::Microsoft::Terminal::Settings::Model::INewContentArgs GetNewTerminalArgs(BuildStartupKind kind) const;

        winrt::hstring Title() { return L"AI Coding Assistant"; }
        uint64_t TaskbarState() { return 0; }
        uint64_t TaskbarProgress() { return 0; }
        bool ReadOnly() { return false; }
        winrt::hstring Icon() const;
        Windows::Foundation::IReference<winrt::Windows::UI::Color> TabColor() const noexcept { return nullptr; }
        winrt::Windows::UI::Xaml::Media::Brush BackgroundBrush() { return Background(); }
#pragma endregion

        void ChatInput_KeyDown(Windows::Foundation::IInspectable const& sender, Windows::UI::Xaml::Input::KeyRoutedEventArgs const& e);
        void SendButton_Click(Windows::Foundation::IInspectable const& sender, Windows::UI::Xaml::RoutedEventArgs const& e);

    private:
        Windows::Foundation::Collections::IObservableVector<TerminalApp::ChatMessage> _messages;
        void _addMessage(hstring author, hstring content);
        fire_and_forget _sendMessage();
    };
}

namespace winrt::TerminalApp::factory_implementation
{
    BASIC_FACTORY(AIChatPaneContent);
}
