# Clinic Appointment & Billing System (C++17)

A small but complete console application built for **CSE 3206 - Software Engineering
Sessional (Lab 6, CO4)**. It manages patients, doctors, appointments, billing and reports,
stores data persistently in CSV files, and is designed to be extended easily.

## Modules
| # | Module | Main classes |
|---|--------|--------------|
| 1 | Patient management | `Patient`, `PatientService` |
| 2 | Doctor management | `Doctor`, `DoctorService` |
| 3 | Appointment scheduling + notifications | `Appointment`, `AppointmentService`, `IAppointmentObserver` |
| 4 | Billing & payment | `Bill`, `BillingService`, `IDiscountStrategy`, `IPaymentGateway` |
| 5 | Reports | `ReportService` |

Persistence: `FileRepository<T>` (CSV files in the data folder). `ClinicFacade` is the single
entry point used by the console UI in `src/main.cpp`.

## Design patterns
| Pattern | Category | Where |
|---------|----------|-------|
| Factory | Creational | `PaymentGatewayFactory`, `DiscountStrategyFactory` |
| Strategy | Behavioral | `IDiscountStrategy` (None / Senior / Child) |
| Observer | Behavioral | `AppointmentService` -> `ConsoleNotifier`, `FileLogNotifier` |
| Adapter | Structural | `CardGatewayAdapter` wraps `ExternalCardProcessor` |
| Facade | Structural | `ClinicFacade` |

Also: Repository (`IRepository<T>`) with dependency injection so tests can use mocks.

## Build, test, run
Requirements: g++ 9+ (C++17), CMake 3.14+, internet access on first build (GoogleTest is
downloaded automatically by CMake).

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure   # 68 unit tests
./scripts/e2e_cli.sh build/clinic_app        # end-to-end console test
./build/clinic_app                           # run (data in ./data, cash payments)
./build/clinic_app mydata card               # custom data folder, card gateway
```

### Coverage and static analysis
```bash
cmake -S . -B build-cov -DENABLE_COVERAGE=ON
cmake --build build-cov -j && ctest --test-dir build-cov
gcovr -r . --filter 'src/' --filter 'include/' --exclude 'src/main.cpp' --txt-summary

cmake -S . -B build-tidy -DENABLE_CLANG_TIDY=ON      # new tool: clang-tidy
cmake --build build-tidy --target clinic_lib
```
(`pip install gcovr clang-tidy` if they are not installed.)

## Project layout
```
include/clinic/   public headers (models, repository, services, patterns, facade)
src/              implementation + main.cpp (console UI)
tests/            GoogleTest/GoogleMock unit tests + mocks.hpp
scripts/          end-to-end console test
docs/             UML diagram, Git workflow, TDD log, learning log template
.github/workflows CI (build, test, clang-tidy, coverage gate)
```

## How to extend
* New discount rule: add a class implementing `IDiscountStrategy`, select it in `DiscountStrategyFactory`.
* New payment method: implement `IPaymentGateway` (or adapt a library) and register it in `PaymentGatewayFactory`.
* New notification channel: implement `IAppointmentObserver` and call `subscribe()` in `ClinicFacade`.
* Switch to a real database: implement `IRepository<T>`; no service code changes.

## Contribution rules
See `docs/GIT_WORKFLOW.md` (branch names, commit messages, pull requests).

cd "/Users/shifathasan/Downloads/ClinicApp"
cmake -S . -B build
cmake --build build
./build/clinic_app

ctest --test-dir build --output-on-failure

so this is...

## Git/GitHub evidence

Screenshot placeholders and instructions are available in [`docs/GIT_EVIDENCE_TEMPLATE.md`](docs/GIT_EVIDENCE_TEMPLATE.md).
# clinicApp
