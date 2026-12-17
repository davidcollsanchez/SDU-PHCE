#ifndef CORE_RPC_H
#define CORE_RPC_H

#include <cstddef>
#include <cstdint>
#include <functional>

// Core 0 asks Core 1 to run a function and gets the result back. The two cores talk
// through two FIFOs, one in each direction. A FIFO slot holds one 32-bit value.
namespace rpc
{
    // A command is one slot: the function's number in the top 8 bits, its argument in
    // the low 24 bits. A result is one slot too.
    constexpr std::uint32_t ARGUMENT_BITS {24};
    constexpr std::uint32_t ARGUMENT_MASK {(1u << ARGUMENT_BITS) - 1u};

    constexpr std::size_t MAX_FUNCTIONS {8};

    // The result if no function has that number
    constexpr std::uint32_t NO_FUNCTION {0xFFFF'FFFF};

    constexpr std::uint32_t pack(std::uint32_t id, std::uint32_t argument)
    {
        return (id << ARGUMENT_BITS) | (argument & ARGUMENT_MASK);
    }

    constexpr std::uint32_t id_of(std::uint32_t command)
    {
        return command >> ARGUMENT_BITS;
    }

    constexpr std::uint32_t argument_of(std::uint32_t command)
    {
        return command & ARGUMENT_MASK;
    }

    // Anything that can be called with one 32-bit value and returns one: a pointer to a
    // function, a lambda or a function object.
    using Function = std::function<std::uint32_t(std::uint32_t)>;

    // Gives a function the number id. Call it before start().
    // Returns false if id is MAX_FUNCTIONS or more.
    bool add(std::uint32_t id, Function function);

    // Starts Core 1 and waits until it is ready.
    void start();

    // Blocking: waits until Core 1 is done, and returns the result.
    std::uint32_t call(std::uint32_t id, std::uint32_t argument);

    // Non-blocking: sends the command and returns at once.
    // Returns false if the FIFO is full.
    bool send(std::uint32_t id, std::uint32_t argument);

    // Non-blocking: true if a result is there.
    bool ready();

    // Returns the result. Call it when ready() is true, or it waits.
    std::uint32_t receive();
}  // namespace rpc

#endif  // CORE_RPC_H
