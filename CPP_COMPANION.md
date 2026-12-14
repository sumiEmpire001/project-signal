# C++ companion

The C++11 core mirrors the Python delivery-health heuristic for bounded task sets. It validates Gregorian dates, counts completed/blocked/overdue tasks, and computes the documented clamped score. The Python CLI remains responsible for JSON parsing and ISO-date conversion.

Host validation: `cmake -S . -B build && cmake --build build && ctest --test-dir build`.

The score is a heuristic, not a predictive risk model. No external project-management system or live task store is integrated.
