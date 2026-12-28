/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "ethernet_dhcp.h"

#ifdef MAINLINE_COMMON_PRISTINE_AOSP
#include <android-base/logging.h>
#include <android-base/properties.h>
#include <linux/input.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace {

// Stock AOSP Device has no constants for these actions.
constexpr int kHighlightFirst = -11;
constexpr int kHighlightLast = -12;
constexpr int kScrollUp = -8;
constexpr int kScrollDown = -9;

int MenuPageSize(Menu* menu) {
    if (auto* text_menu = dynamic_cast<TextMenu*>(menu)) {
        return std::max(1, static_cast<int>(text_menu->MenuEnd() - text_menu->MenuStart()));
    }
    return 1;
}

}  // namespace

class PcRecoveryUI : public EthernetDhcpRecoveryUI {
  protected:
    size_t ShowMenu(std::unique_ptr<Menu>&& menu, bool menu_only,
                    const std::function<int(int, bool)>& key_handler) override;
    void ShowFile(FILE* fp) override;

  private:
    int SelectLastMenuItem(int selected);
};

int PcRecoveryUI::SelectLastMenuItem(int selected) {
    while (true) {
        int next = SelectMenu(selected + 1);
        if (next <= selected) {
            // Non-scrollable menus wrap past the last item.
            if (next < selected) {
                return SelectMenu(selected);
            }
            return selected;
        }
        selected = next;
    }
}

class PcDevice : public EthernetAlwaysUpDevice {
  public:
    PcDevice(PcRecoveryUI* ui, std::string interface)
        : EthernetAlwaysUpDevice(ui, std::move(interface)) {}

    int HandleMenuKey(int key, bool visible) override;
};

size_t PcRecoveryUI::ShowMenu(std::unique_ptr<Menu>&& menu, bool menu_only,
                              const std::function<int(int, bool)>& key_handler) {
    FlushKeys();

    if (IsKeyInterrupted()) return static_cast<size_t>(KeyError::INTERRUPTED);

    CHECK(menu != nullptr);

    menu_ = std::move(menu);
    Redraw();

    int selected = menu_->selection();
    int chosen_item = -1;
    while (chosen_item < 0) {
        int key = WaitKey();
        if (key == static_cast<int>(KeyError::INTERRUPTED)) {
            return static_cast<size_t>(KeyError::INTERRUPTED);
        }
        if (key == static_cast<int>(KeyError::TIMED_OUT)) {
            if (WasTextEverVisible()) {
                continue;
            }
            LOG(INFO) << "Timed out waiting for key input; rebooting.";
            menu_.reset();
            Redraw();
            return static_cast<size_t>(KeyError::TIMED_OUT);
        }

        bool visible = IsTextVisible();
        int action = key_handler(key, visible);
        if (action < 0) {
            switch (action) {
                case Device::kHighlightUp:
                    selected = SelectMenu(--selected);
                    break;
                case Device::kHighlightDown:
                    selected = SelectMenu(++selected);
                    break;
                case kHighlightFirst:
                    selected = SelectMenu(0);
                    break;
                case kHighlightLast:
                    selected = SelectLastMenuItem(selected);
                    break;
                case kScrollUp:
                    selected = SelectMenu(selected - MenuPageSize(menu_.get()));
                    break;
                case kScrollDown:
                    selected = SelectMenu(selected + MenuPageSize(menu_.get()));
                    break;
                case Device::kInvokeItem:
                    chosen_item = selected;
                    break;
                case Device::kNoAction:
                    break;
            }
        } else if (!menu_only) {
            chosen_item = action;
        }
    }

    menu_.reset();
    Redraw();

    return chosen_item;
}

void PcRecoveryUI::ShowFile(FILE* fp) {
    std::vector<off_t> offsets;
    offsets.push_back(ftello(fp));
    ClearText();

    struct stat sb;
    fstat(fileno(fp), &sb);

    bool show_prompt = false;
    while (true) {
        if (show_prompt) {
            PrintOnScreenOnly("--(%d%% of %d bytes)--",
                              static_cast<int>(100 * (double(ftello(fp)) / double(sb.st_size))),
                              static_cast<int>(sb.st_size));
            Redraw();
            while (show_prompt) {
                show_prompt = false;
                int key = WaitKey();
                if (key == static_cast<int>(KeyError::INTERRUPTED)) return;
                if (key == KEY_POWER || key == KEY_ENTER || key == KEY_BACKSPACE ||
                    key == KEY_BACK || key == KEY_HOMEPAGE || key == KEY_ESC ||
                    key == KEY_LEFTMETA || key == KEY_RIGHTMETA) {
                    return;
                } else if (key == KEY_UP || key == KEY_VOLUMEUP || key == KEY_SCROLLUP ||
                           key == KEY_PAGEUP) {
                    if (offsets.size() <= 1) {
                        show_prompt = true;
                    } else {
                        offsets.pop_back();
                        fseek(fp, offsets.back(), SEEK_SET);
                    }
                } else {
                    if (feof(fp)) {
                        return;
                    }
                    offsets.push_back(ftello(fp));
                }
            }
            ClearText();
        }

        int ch = getc(fp);
        if (ch == EOF) {
            while (text_row_ < text_rows_ - 1) PutChar('\n');
            show_prompt = true;
        } else {
            PutChar(ch);
            if (text_col_ == 0 && text_row_ >= text_rows_ - 1) {
                show_prompt = true;
            }
        }
    }
}

int PcDevice::HandleMenuKey(int key, bool visible) {
    if (!visible) {
        return kNoAction;
    }

    switch (key) {
        case KEY_HOME:
            return kHighlightFirst;
        case KEY_END:
            return kHighlightLast;
        case KEY_PAGEUP:
        case KEY_SCROLLUP:
            return kScrollUp;
        case KEY_PAGEDOWN:
        case KEY_SCROLLDOWN:
            return kScrollDown;
        default:
            return EthernetAlwaysUpDevice::HandleMenuKey(key, visible);
    }
}
#endif

Device* make_device() {
#ifdef MAINLINE_COMMON_PRISTINE_AOSP
    std::string eth_device =
            android::base::GetProperty("vendor.recovery.ethernet.dhcp.iface", "eth0");
    auto* ui = new PcRecoveryUI;
    return new PcDevice(ui, eth_device);
#else
    return MakeEthernetDhcpDevice();
#endif
}
