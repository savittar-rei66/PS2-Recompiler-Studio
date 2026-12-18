case 0x08: { // ADDI
    const std::int64_t sum =
        static_cast<std::int32_t>(source) +
        static_cast<std::int64_t>(signed_immediate);

    if (sum < INT32_MIN || sum > INT32_MAX) {
        return ExecutionResult::UNSUPPORTED_INSTRUCTION;
    }

    result = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(sum)
    );
    break;
}

case 0x09: // ADDIU
    result = address;
    break;
