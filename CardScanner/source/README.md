# Source – Layered Architecture

- **infrastructure/** – OS and external adapters (camera, device enumeration, persistence).
- **core/** – Domain entities, interfaces, and shared types (no UI or I/O).
- **application/** – Use cases and application services (orchestration).
- **presentation/** – UI and view logic (Qt widgets, view models).

Dependencies flow inward: presentation → application → core; infrastructure implements core interfaces.
