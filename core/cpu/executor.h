case 0x22: { // SUB
    const std::int64_t difference =
        static_cast<std::int32_t>(source) -
        static_cast<std::int64_t>(
            static_cast<std::int32_t>(target)
        );

    if (difference < INT32_MIN || difference > INT32_MAX) {
        return ExecutionResult::UNSUPPORTED_INSTRUCTION;
    }

    result = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(difference)
    );
    break;
}

case 0x23: // SUBU
    result = source - target;
    break;
