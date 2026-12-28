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

#include <android-base/properties.h>
#include <recovery_ui/ethernet_device.h>
#include <recovery_ui/ethernet_ui.h>

#ifdef MAINLINE_COMMON_PRISTINE_AOSP
#include <android-base/logging.h>
#include <android-base/unique_fd.h>
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <linux/if.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

#include <memory>
#include <string>
#include <utility>
#include <vector>
#endif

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
void EthernetDhcpRecoveryUI::SetTitle(const std::vector<std::string>& lines) {
    EthernetRecoveryUI::SetTitle(lines);

    for (const auto& address : ipv4_addresses_) {
        title_lines_.push_back("IPv4 address - " + address);
    }
}

void EthernetDhcpRecoveryUI::SetIPv4Addresses(std::vector<std::string> addresses) {
    ipv4_addresses_ = std::move(addresses);
}

// Stock EthernetDevice brings the interface down in recovery, which drops
// DHCP and ethernet ADB. Keep it up and publish the addresses on the title.
class EthernetAlwaysUpDevice : public EthernetDevice {
  public:
    EthernetAlwaysUpDevice(EthernetDhcpRecoveryUI* ui, std::string interface)
        : EthernetDevice(ui, interface),
          ui_(ui),
          interface_(std::move(interface)),
          ctl_sock_(socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0)) {
        if (ctl_sock_ < 0) {
            PLOG(ERROR) << "Failed to open socket";
        }
    }

    void PreRecovery() override { BringupAndShowAddresses(); }

    void PreFastboot() override {
        android::base::SetProperty("fastbootd.protocol", "tcp");
        BringupAndShowAddresses();
    }

  private:
    void BringupAndShowAddresses();
    bool BringupInterface();
    int SetInterfaceFlags(unsigned set, unsigned clr);
    void UpdateTitleAddresses(bool interface_up);

    EthernetDhcpRecoveryUI* ui_;
    std::string interface_;
    android::base::unique_fd ctl_sock_;
};

void EthernetAlwaysUpDevice::BringupAndShowAddresses() {
    bool interface_up = BringupInterface();
    // Give DHCP a moment to assign an address before the title is drawn.
    sleep(1);
    UpdateTitleAddresses(interface_up);
}

bool EthernetAlwaysUpDevice::BringupInterface() {
    if (SetInterfaceFlags(IFF_UP, 0) < 0) {
        LOG(ERROR) << "Failed to bring up interface";
        return false;
    }
    return true;
}

int EthernetAlwaysUpDevice::SetInterfaceFlags(unsigned set, unsigned clr) {
    struct ifreq ifr;

    if (ctl_sock_ < 0) {
        return -1;
    }

    memset(&ifr, 0, sizeof(struct ifreq));
    strncpy(ifr.ifr_name, interface_.c_str(), IFNAMSIZ);
    ifr.ifr_name[IFNAMSIZ - 1] = 0;

    if (ioctl(ctl_sock_, SIOCGIFFLAGS, &ifr) < 0) {
        PLOG(ERROR) << "Failed to get interface active flags";
        return -1;
    }
    ifr.ifr_flags = (ifr.ifr_flags & (~clr)) | set;

    if (ioctl(ctl_sock_, SIOCSIFFLAGS, &ifr) < 0) {
        PLOG(ERROR) << "Failed to set interface active flags";
        return -1;
    }

    return 0;
}

void EthernetAlwaysUpDevice::UpdateTitleAddresses(bool interface_up) {
    ui_->SetIPv4Addresses({});
    ui_->SetIPv6LinkLocalAddress();

    if (!interface_up) {
        return;
    }

    struct ifaddrs* ifaddr;
    if (getifaddrs(&ifaddr) == -1) {
        PLOG(ERROR) << "Failed to get interface addresses";
        return;
    }

    std::unique_ptr<struct ifaddrs, decltype(&freeifaddrs)> guard{ifaddr, freeifaddrs};
    std::vector<std::string> ipv4_addresses;
    for (struct ifaddrs* ifa = ifaddr; ifa != nullptr; ifa = ifa->ifa_next) {
        if (ifa->ifa_addr == nullptr || interface_ != ifa->ifa_name) {
            continue;
        }

        if (ifa->ifa_addr->sa_family == AF_INET) {
            auto current_addr = reinterpret_cast<struct sockaddr_in*>(ifa->ifa_addr);
            char addrstr[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, reinterpret_cast<const void*>(&current_addr->sin_addr), addrstr,
                      INET_ADDRSTRLEN);
            LOG(INFO) << "Our IPv4 address is " << addrstr;
            ipv4_addresses.emplace_back(addrstr);
        } else if (ifa->ifa_addr->sa_family == AF_INET6) {
            auto current_addr = reinterpret_cast<struct sockaddr_in6*>(ifa->ifa_addr);
            if (!IN6_IS_ADDR_LINKLOCAL(&(current_addr->sin6_addr))) {
                continue;
            }

            char addrstr[INET6_ADDRSTRLEN];
            inet_ntop(AF_INET6, reinterpret_cast<const void*>(&current_addr->sin6_addr), addrstr,
                      INET6_ADDRSTRLEN);
            LOG(INFO) << "Our IPv6 link-local address is " << addrstr;
            ui_->SetIPv6LinkLocalAddress(addrstr);
        }
    }
    ui_->SetIPv4Addresses(std::move(ipv4_addresses));
}
#endif

Device* make_device() {
    std::string eth_device =
            android::base::GetProperty("vendor.recovery.ethernet.dhcp.iface", "eth0");
    auto* ui = new EthernetDhcpRecoveryUI;
#ifdef MAINLINE_COMMON_PRISTINE_AOSP
    return new EthernetAlwaysUpDevice(ui, eth_device);
#else
    return new EthernetDevice(ui, eth_device);
#endif
}
