// SPDX-License-Identifier: Apache-2.0
// SPDX-FileCopyrightText: Copyright OpenBMC Authors

#pragma once

#include "sdeventplus.hpp"

#include <phosphor-logging/lg2.hpp>
#include <sdeventplus/clock.hpp>
#include <sdeventplus/event.hpp>
#include <sdeventplus/utility/timer.hpp>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

namespace phosphor::fan::monitor::multi_chassis
{

/**
 * @class FanController
 *
 * Provides methods to bind a fan controller driver to its respective
 * controller. A configurable delay before doing the bind is included in case
 * the controller needs time to initialize after being connected to the system
 * (e.g. after a hotplug).
 */
class FanController
{
  public:
    FanController() = delete;
    ~FanController() = default;
    FanController(const FanController&) = delete;
    FanController& operator=(const FanController&) = delete;
    FanController(FanController&&) = delete;
    FanController& operator=(FanController&&) = delete;

    /**
     * @brief Constructor
     * @param[in] address - The bus-address string as used by drivers
     *                      in sysfs.
     * @param[in] driver - The I2C driver name in sysfs
     * @param[in] bindDelayInMS - The time in milliseconds to wait
     *            before actually doing the bind.
     */
    FanController(const std::string& address, const std::string& driver,
                  size_t bindDelayInMS) :
        address(address), path(baseDriverPath / driver),
        bindDelay(bindDelayInMS),
        timer(util::SDEventPlus::getEvent(),
              std::bind(&FanController::bindTimerExpired, this))
    {}

    /**
     * @brief Kicks off the timer to do the actual bind
     */
    void bind()
    {
        timer.restartOnce(std::chrono::milliseconds{bindDelay});
    }

    /**
     * @brief Stops the bind timer if running and unbinds the device
     */
    void unbind()
    {
        if (timer.isEnabled())
        {
            timer.setEnabled(false);
        }

        unbindDevice();
    }

  private:
    /**
     * @brief When the bind timer expires it will bind the device.
     */
    void bindTimerExpired() const
    {
        unbindDevice();

        auto bindPath = path / "bind";
        std::ofstream bind{bindPath};
        if (bind.good())
        {
            lg2::info("Binding fan controller device with address {ADDRESS}",
                      "ADDRESS", address);
            bind << address;
        }

        if (bind.fail())
        {
            lg2::error(
                "Error while binding fan controller device with path {PATH}"
                " and address {ADDR}",
                "PATH", bindPath, "ADDR", address);
        }
    }

    /**
     * @brief Unbinds the device.
     */
    void unbindDevice() const
    {
        auto devicePath = path / address;
        if (!std::filesystem::exists(devicePath))
        {
            return;
        }

        auto unbindPath = path / "unbind";
        std::ofstream unbind{unbindPath};
        if (unbind.good())
        {
            lg2::info("Unbinding fan controller device with address {ADDRESS}",
                      "ADDRESS", address);
            unbind << address;
        }

        if (unbind.fail())
        {
            lg2::error("Error while unbinding fan controller device with path"
                       " {PATH} and address {ADDR}",
                       "PATH", unbindPath, "ADDR", address);
        }
    }

    /** @brief The base I2C drivers directory in sysfs */
    const std::filesystem::path baseDriverPath{"/sys/bus/i2c/drivers"};

    /**
     * @brief The address string with the i2c bus and address.
     * Example: '32-0050'
     */
    const std::string address;

    /** @brief The path to the driver dir */
    const std::filesystem::path path;

    /** @brief Number of milliseconds to delay to actually do the bind. */
    const size_t bindDelay{};

    /** @brief The timer to do the delay with */
    sdeventplus::utility::Timer<sdeventplus::ClockId::Monotonic> timer;
};
} // namespace phosphor::fan::monitor::multi_chassis
