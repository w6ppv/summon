# Summon

Pick an AI model and an agent, and launch it.

- Models: qwen3.8, llama3.1, gemma4:26b (Ollama), Local AI 27B (SGLang gateway)
- Agents: omp or Hermes (terminal, or the Hermes desktop app)

While Local AI is running, its 27B model holds the GPU, so Ollama models can't
launch; the Launch button is disabled and says so until it is stopped.

Keyboard: Up/Down model, Left/Right agent, T Hermes terminal/desktop,
Space launch, ? shortcuts, Q quit.

Build and test:

```sh
bin/build
bin/test
```

`cmake --install build --prefix ~/.local` puts it in the launcher; the
package recipe lives in [omacom/omarchy-pkgs](https://github.com/omacom/omarchy-pkgs).
