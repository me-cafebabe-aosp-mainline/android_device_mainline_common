#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# AI agent detection and guidance
if [ -n "$CLAUDECODE" ] || [ -n "$CURSOR_AGENT" ] || [ -n "$CURSOR_TRACE_ID" ] || \
   [ -n "$CODEX_CI" ] || [ -n "$CODEX_SANDBOX" ] || [ -n "$CODEX_THREAD_ID" ] || \
   [ -n "$GEMINI_CLI" ] || [ -n "$COPILOT_AGENT" ] || [ -n "$COPILOT_AGENT_SESSION_ID" ] || \
   [ -n "$VSCODE_AGENT" ] || [ -n "$WINDSURF_AGENT" ] || [ -n "$CLINE_ACTIVE" ] || \
   [ -n "$OPENCODE" ] || [ -n "$OPENCODE_CLIENT" ] || [ -n "$AUGMENT_AGENT" ] || \
   [ -n "$ANTIGRAVITY_AGENT" ]; then
    if [ -z "$BUILDING_BY_AI_AGENT" ]; then
        echo ""
        echo "ERROR: AI agent detected but BUILDING_BY_AI_AGENT is not set."
        echo ""
        echo "Before proceeding, you must:"
        echo "  1. Read and follow AGENTS.md from the 'agents' repository at the AOSP source tree root. If absent, clone it from https://github.com/me-cafebabe-aosp-mainline/android_agents and read its README.md. Keep it up-to-date."
        echo "  2. Read the mainline device tree documentation index at device/mainline/common/docs/README.md if you are working on devices running mainline-style kernel."
        echo "  3. Read the component's agent instructions (AGENTS.md, CLAUDE.md, etc.) before working on any component. Changes violating its guidelines will be rejected by its upstream."
        echo ""
        echo "To proceed, export BUILDING_BY_AI_AGENT=1 before sourcing build/envsetup.sh:"
        echo "  export BUILDING_BY_AI_AGENT=1; source build/envsetup.sh"
        echo ""
        exit 1
    fi
fi
