# My Sweet Home (MSH)

CENG-464 Design Patterns with C++ dönem projesi.

- Dil: C++98
- Build: CMake
- VCS: git

## Klasörler

| Klasör | Sorumlu |
|---|---|
| devices/ | Developer 1 |
| core/ | Developer 2 |
| ui/ | Developer 3 |
| docs/ | Integrator |

## Branch'ler

- main: çalışan, demo verilebilir sürüm
- integration: modüllerin birleştirildiği branch (sadece integrator merge eder)
- dev1-devices, dev2-core, dev3-ui: developer branch'leri

## Commit kuralı

Format: `modül: ne yapıldı`
Örnek: `devices: add Light class with Prototype clone()`
