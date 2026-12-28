/*
 * Copyright (C) 2020 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <recovery_ui/device.h>
#include <recovery_ui/ethernet_device.h>
#include <recovery_ui/ethernet_ui.h>

#include <string>
#include <vector>

class EthernetDhcpRecoveryUI : public EthernetRecoveryUI {
  public:
    bool IsUsbConnected() override { return true; }

#ifdef MAINLINE_COMMON_PRISTINE_AOSP
    void SetTitle(const std::vector<std::string>& lines) override;
    void SetIPv4Addresses(std::vector<std::string> addresses);

  private:
    std::vector<std::string> ipv4_addresses_;
#endif
};

#ifdef MAINLINE_COMMON_PRISTINE_AOSP
// Stock EthernetDevice brings the interface down in recovery, which drops
// the address assigned by components/dhcp and ethernet ADB.
class EthernetAlwaysUpDevice : public EthernetDevice {
  public:
    EthernetAlwaysUpDevice(EthernetDhcpRecoveryUI* ui, std::string interface);

    void PreRecovery() override;
    void PreFastboot() override;

  private:
    void BringupAndShowAddresses();
    bool BringupInterface();
    int SetInterfaceFlags(unsigned set, unsigned clr);
    void UpdateTitleAddresses(bool interface_up);

    EthernetDhcpRecoveryUI* ui_;
    std::string interface_;
    android::base::unique_fd ctl_sock_;
};
#endif

Device* MakeEthernetDhcpDevice();
