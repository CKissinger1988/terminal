// Copyright (c) Microsoft Corporation.
// Licensed under the MIT license.

#pragma once

#include <string>
#include <vector>
#include <filesystem>

namespace winrt::TerminalApp::implementation
{
    struct ProjectContext
    {
        std::wstring name;
        std::wstring path;
        std::wstring instructions;
    };

    class WorkspaceScanner
    {
    public:
        static std::vector<ProjectContext> Scan(const std::wstring& rootPath)
        {
            std::vector<ProjectContext> contexts;
            try
            {
                for (const auto& entry : std::filesystem::directory_iterator(rootPath))
                {
                    if (entry.is_directory())
                    {
                        auto geminiMd = entry.path() / L"GEMINI.md";
                        auto agentsMd = entry.path() / L"AGENTS.md";
                        
                        if (std::filesystem::exists(geminiMd) || std::filesystem::exists(agentsMd))
                        {
                            ProjectContext ctx;
                            ctx.name = entry.path().filename().wstring();
                            ctx.path = entry.path().wstring();
                            
                            // Load instructions if needed
                            contexts.push_back(ctx);
                        }
                    }
                }
            }
            catch (...) {}
            return contexts;
        }
    };
}
