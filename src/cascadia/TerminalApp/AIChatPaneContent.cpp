// Copyright (c) Microsoft Corporation.
// Licensed under the MIT license.

#include "pch.h"
#include "AIChatPaneContent.h"
#include "AIChatPaneContent.g.cpp"
#include "ChatMessage.g.cpp"
#include "AIEngine.h"
#include "WorkspaceScanner.h"

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Input;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Foundation::Collections;

namespace winrt::TerminalApp::implementation
{
    AIChatPaneContent::AIChatPaneContent()
    {
        InitializeComponent();
        _messages = winrt::single_threaded_observable_vector<TerminalApp::ChatMessage>();
        ChatList().ItemsSource(_messages);
        _addMessage(L"AI", L"Hello! I am your native AI Coding Assistant. How can I help you today?");
    }

    void AIChatPaneContent::Focus(FocusState reason)
    {
        ChatInput().Focus(reason);
    }

    void AIChatPaneContent::Close()
    {
        CloseRequested.raise(*this, nullptr);
    }

    winrt::Microsoft::Terminal::Settings::Model::INewContentArgs AIChatPaneContent::GetNewTerminalArgs(BuildStartupKind) const
    {
        return nullptr; 
    }

    hstring AIChatPaneContent::Icon() const
    {
        return L"\xE946"; // Info icon
    }

    FrameworkElement AIChatPaneContent::GetRoot()
    {
        return *this;
    }

    void AIChatPaneContent::ChatInput_KeyDown(IInspectable const&, KeyRoutedEventArgs const& e)
    {
        if (e.Key() == winrt::Windows::System::VirtualKey::Enter)
        {
            _sendMessage();
        }
    }

    void AIChatPaneContent::SendButton_Click(IInspectable const&, RoutedEventArgs const&)
    {
        _sendMessage();
    }

    void AIChatPaneContent::_addMessage(hstring author, hstring content)
    {
        _messages.Append(winrt::make<ChatMessage>(author, content));
        ChatList().ScrollIntoView(_messages.GetAt(_messages.Size() - 1));
    }

    fire_and_forget AIChatPaneContent::_sendMessage()
    {
        auto prompt = ChatInput().Text();
        if (prompt.empty()) co_return;

        _addMessage(L"You", prompt);
        ChatInput().Text(L"");

        // Scan for context in D:/
        auto contexts = WorkspaceScanner::Scan(L"D:/");
        std::wstring fullPrompt = L"Workspace Context:\n";
        for (const auto& ctx : contexts)
        {
            fullPrompt += L"Project: " + ctx.name + L" at " + ctx.path + L"\n";
        }
        fullPrompt += L"\nTask: " + std::wstring(prompt);

        // Execute engine query
        MockEngine engine; // Defaults to mock for safety in build
        auto response = co_await engine.Query(winrt::hstring(fullPrompt));
        _addMessage(L"AI", response);
    }
}
