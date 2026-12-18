case 0x20: { // ADD
    const std::int64_t sum =
        static_cast<std::int32_t>(source) +
        static_cast<std::int32_t>(target);

    if (sum < INT32_MIN || sum > INT32_MAX) {
        return ExecutionResult::UNSUPPORTED_INSTRUCTION;
    }

    result = static_cast<std::uint32_t>(sum);
    break;
}

case 0x21: // ADDU
    result = source + target;
    break;

case 0x22: { // SUB
    const std::int64_t difference =
        static_cast<std::int32_t>(source) -
        static_cast<std::int32_t>(target);

    if (difference < INT32_MIN || difference > INT32_MAX) {
        return ExecutionResult::UNSUPPORTED_INSTRUCTION;
    }

    result = static_cast<std::uint32_t>(difference);
    break;
}

case 0x23: // SUBU
    result = source - target;
    break;
