#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "clinic/discount.hpp"
#include "clinic/observer.hpp"
#include "clinic/payment.hpp"
#include "mocks.hpp"

using namespace clinic;
using ::testing::Return;
using ::testing::StrictMock;

// ---- Strategy ----
TEST(DiscountStrategyTest, EachStrategyComputesItsOwnDiscount) {
    EXPECT_DOUBLE_EQ(NoDiscount().discountFor(1000), 0.0);
    EXPECT_NEAR(SeniorDiscount().discountFor(1000), 200.0, 1e-9);
    EXPECT_NEAR(ChildDiscount().discountFor(1000), 100.0, 1e-9);
}

TEST(DiscountStrategyTest, FactorySelectsByAge) {
    EXPECT_EQ(DiscountStrategyFactory::forAge(5)->name(), "child");
    EXPECT_EQ(DiscountStrategyFactory::forAge(11)->name(), "child");
    EXPECT_EQ(DiscountStrategyFactory::forAge(12)->name(), "none");
    EXPECT_EQ(DiscountStrategyFactory::forAge(59)->name(), "none");
    EXPECT_EQ(DiscountStrategyFactory::forAge(60)->name(), "senior");
    EXPECT_EQ(DiscountStrategyFactory::forAge(90)->name(), "senior");
}

// ---- Factory ----
TEST(PaymentFactoryTest, CreatesKnownGateways) {
    EXPECT_EQ(PaymentGatewayFactory::create("cash")->name(), "cash");
    EXPECT_EQ(PaymentGatewayFactory::create("card")->name(), "card");
}

TEST(PaymentFactoryTest, UnknownGatewayThrows) {
    EXPECT_THROW(PaymentGatewayFactory::create("bitcoin"), std::invalid_argument);
}

TEST(CashGatewayTest, AcceptsOnlyPositiveAmounts) {
    CashGateway cash;
    EXPECT_TRUE(cash.charge(1, 10.0));
    EXPECT_FALSE(cash.charge(1, 0.0));
}

// ---- Adapter with the third-party library mocked ----
TEST(CardAdapterTest, ConvertsAmountToCentsAndReferenceString) {
    auto processor = std::make_unique<StrictMock<MockCardProcessor>>();
    EXPECT_CALL(*processor, chargeCents("BILL-7", 40050L)).WillOnce(Return(0));
    CardGatewayAdapter adapter(std::move(processor));
    EXPECT_TRUE(adapter.charge(7, 400.50));
}

TEST(CardAdapterTest, NonZeroReturnCodeMeansDeclined) {
    auto processor = std::make_unique<StrictMock<MockCardProcessor>>();
    EXPECT_CALL(*processor, chargeCents(::testing::_, ::testing::_)).WillOnce(Return(5));
    CardGatewayAdapter adapter(std::move(processor));
    EXPECT_FALSE(adapter.charge(1, 10.0));
}

TEST(CardAdapterTest, NullProcessorIsRejected) {
    EXPECT_THROW(CardGatewayAdapter(nullptr), std::invalid_argument);
}

TEST(ExternalCardProcessorTest, DefaultImplementationValidatesInput) {
    ExternalCardProcessor real;
    EXPECT_EQ(real.chargeCents("BILL-1", 1000), 0);
    EXPECT_NE(real.chargeCents("", 1000), 0);
    EXPECT_NE(real.chargeCents("BILL-1", 0), 0);
    EXPECT_NE(real.chargeCents("BILL-1", 999999999L), 0);
}

// ---- Observer implementations ----
TEST(NotifierTest, ConsoleNotifierWritesDescription) {
    std::ostringstream out;
    ConsoleNotifier notifier(out);
    notifier.onEvent({EventType::Booked, Appointment{3, 1, 2, "2026-12-01", "09:30",
                                                     AppointmentStatus::Scheduled}});
    EXPECT_NE(out.str().find("Appointment #3 BOOKED"), std::string::npos);
    EXPECT_NE(out.str().find("2026-12-01 at 09:30"), std::string::npos);
}

TEST(NotifierTest, DescribeCoversAllEventTypes) {
    Appointment a{1, 1, 1, "2026-12-01", "09:00", AppointmentStatus::Scheduled};
    EXPECT_NE(describe({EventType::Cancelled, a}).find("CANCELLED"), std::string::npos);
    EXPECT_NE(describe({EventType::Completed, a}).find("COMPLETED"), std::string::npos);
}
