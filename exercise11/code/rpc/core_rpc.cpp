#include "core_rpc.h"

#include <array>
#include <cstdint>
#include <utility>

#include "pico/multicore.h"
#include "pico/time.h"

namespace
{
    constexpr std::uint32_t READY {0};

    // After a flash, the Debug Probe stops Core 1 once more, a moment after the program
    // starts. Core 1 must start after that, or it is lost.
    constexpr std::uint32_t PROBE_MS {500};

    // The function for each number. Empty until add() fills it.
    std::array<rpc::Function, rpc::MAX_FUNCTIONS> functions {};

    // Runs on Core 1, forever: takes a command, runs its function, sends the result.
    void serve()
    {
        multicore_fifo_push_blocking(READY);

        while (true)
        {
            // Waits here until Core 0 sends a command
            const std::uint32_t command {multicore_fifo_pop_blocking()};
            const std::uint32_t id {rpc::id_of(command)};

            // An empty std::function converts to false
            std::uint32_t result {rpc::NO_FUNCTION};
            if (id < rpc::MAX_FUNCTIONS && functions[id])
            {
                // The same call for a function pointer, a lambda and a function object
                result = functions[id](rpc::argument_of(command));
            }
            multicore_fifo_push_blocking(result);
        }
    }
}  // namespace

bool rpc::add(std::uint32_t id, Function function)
{
    if (id >= MAX_FUNCTIONS)
    {
        return false;
    }
    // std::move: the std::function is handed over, not copied
    functions[id] = std::move(function);
    return true;
}

void rpc::start()
{
    sleep_ms(PROBE_MS);
    multicore_launch_core1(serve);
    multicore_fifo_pop_blocking();  // READY
}

std::uint32_t rpc::call(std::uint32_t id, std::uint32_t argument)
{
    multicore_fifo_push_blocking(pack(id, argument));
    return receive();
}

bool rpc::send(std::uint32_t id, std::uint32_t argument)
{
    if (!multicore_fifo_wready())
    {
        return false;
    }
    multicore_fifo_push_blocking(pack(id, argument));
    return true;
}

bool rpc::ready()
{
    return multicore_fifo_rvalid();
}

std::uint32_t rpc::receive()
{
    return multicore_fifo_pop_blocking();
}
