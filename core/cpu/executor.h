case 0x20: { // ADD
    const std::int64_t sum =
        static_cast<std::int32_t>(source) +
        static_cast<std::int64_t>(
            static_cast<std::int32_t>(target)
        );

    if (sum < INT32_MIN || sum > INT32_MAX) {
        return ExecutionResult::UNSUPPORTED_INSTRUCTION;
    }

    result = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(sum)
    );
    break;
}

case 0x21: // ADDU
    result = source + target;
    break;
