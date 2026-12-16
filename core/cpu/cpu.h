const ExecutionResult result =
    Executor::execute(state, instruction,
                      const_cast<memory::MainRam&>(ram));
CpuStepResult step(memory::MainRam& ram)
