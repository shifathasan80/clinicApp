# TDD log (fill in as you work - one row per behaviour)

Cycle: RED (write a failing test) -> GREEN (smallest code to pass) -> REFACTOR.

| # | Behaviour | Test name | Red commit | Green commit | Refactor? |
|---|-----------|-----------|-----------|--------------|-----------|
| 1 | Patient age must be 0-120 | PatientServiceTest.RejectsInvalidInput | | | |
| 2 | Doctor cannot be double booked | AppointmentFixture.DoubleBookingSameDoctorSlotIsRejected | | | |
| 3 | Cancelled slot can be rebooked | AppointmentFixture.CancelledSlotCanBeRebooked | | | |
| 4 | Senior gets 20% discount | BillingFixture.SeniorGetsTwentyPercentOff | | | |
| 5 | Declined payment leaves bill unpaid | BillingFixture.DeclinedPaymentLeavesBillUnpaid | | | |
| 6 | Revenue counts only paid bills | ReportServiceTest.RevenueCountsOnlyPaidBills | | | |

Mocks used: `MockRepository<T>` (database), `MockGateway` (payment), `MockCardProcessor`
(third-party network library), `MockObserver` (notification channel). See `tests/mocks.hpp`.
