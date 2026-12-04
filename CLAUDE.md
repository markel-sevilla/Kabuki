# Project Collaboration Rules

## Scope and Consent

- Do not change files or workspace state without the user's explicit consent.
- Ask before edits, file creation, dependency changes, builds that modify generated files, or other state-changing actions.
- Read-only analysis and inspection do not require an edit request.

## Implementation Style

- Follow the existing code style and abstractions in Kabuki.
- Make the smallest change needed for the requested behavior.
- Preserve nearby naming, formatting, indentation, ownership, and pass/buffer conventions.
- Prefer existing `KPass`, `KBuffer`, `KRenderer`, and `KLight` abstractions over introducing a new architecture.
- Avoid unrelated refactors and cleanup during focused changes.
- Warnings and style cleanup remain separate tasks unless the user explicitly asks for them.

## Deferred Rendering Workflow

- Keep the pencil, hatching, contour, distortion, and edge-detection subsystem independent and deferred for later migration.
- Work through deferred-rendering passes incrementally.
- Preserve the pass flow: shadow pass, geometry pass, ambient pass, directional-light pass, point-light pass, and display pass.
- Use named G-buffer attachments for position, normal, diffuse/specular, and depth.
- Keep accumulation in `Pixel` explicit and restore OpenGL state after each pass.
- Reuse shaders and techniques from `AdvancedRenderingTechniques` as reference implementations, adapting them to Kabuki's abstractions.

## Validation

- Compile after edits with the project's existing build workflow.
- Report build warnings separately and do not modify them unless requested.
- Use focused runtime or debugger checks when OpenGL state or framebuffer behavior is involved.
- Explain any unresolved or newly introduced risk clearly.
