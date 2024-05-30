#include <sstream>
#include <iomanip>
#include "Part.h"

Part::Part(int partId, Facility* facility, double amountRepaid, std::string repaymentDate)
        : partId(partId), facility(facility), amountRepaid(amountRepaid), repaymentDate(repaymentDate) {}

int Part::getPartId() const {
    return partId;
}

void Part::setPartId(int partId) {
    Part::partId = partId;
}

const Facility* Part::getFacility() const {
    return facility;
}

void Part::setFacility(Facility* facility) {
    Part::facility = facility;
}

double Part::getAmountRepaid() const {
    return amountRepaid;
}

void Part::setAmountRepaid(double amountRepaid) {
    Part::amountRepaid = amountRepaid;
}

const std::string& Part::getRepaymentDate() const {
    return repaymentDate;
}

void Part::setRepaymentDate(const std::string& repaymentDate) {
    Part::repaymentDate = repaymentDate;
}

double Part::computeInterestPayment() {
    double dailyRate = this->facility->getInterestRate() / 365.0;

    int days = Part::daysBetweenDates(facility->getStartDate(), facility->getEndDate());

    return this->facility->getAmount() * dailyRate * days;
}

void Part::receivePayment() {
    double amountReceived = facility->getAmount() + computeInterestPayment();
    // Only modify when there is no money left in the facility
    if( facility->getAmount() >= 0.01) {
        amountRepaid = amountReceived;
        facility->setAmount(0.0);
        facility->checkDealStatus();
        // Get current time
        std::time_t t = std::time(nullptr);
        std::tm* now = std::localtime(&t);

        // Create a string stream to format the date
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << (now->tm_mon + 1) << '-'
            << std::setw(2) << std::setfill('0') << now->tm_mday << '-'
            << (now->tm_year + 1900);

        // Return the formatted date as a string
        this->setRepaymentDate(oss.str());
    }
}

int Part::daysBetweenDates(const std::string& startDateStr, const std::string& endDateStr) {
    std::tm startDate = Part::parseDate(startDateStr);
    std::tm endDate = Part::parseDate(endDateStr);

    std::time_t start_time = std::mktime(&startDate);
    std::time_t end_time = std::mktime(&endDate);

    auto duration = std::difftime(end_time, start_time);
    int days = duration / (60 * 60 * 24);
    return days;
}

std::tm Part::parseDate(const std::string& dateStr) {
    std::tm tm = {};
    std::istringstream ss(dateStr);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    tm.tm_hour = 0;
    tm.tm_min = 0;
    tm.tm_sec = 0;
    tm.tm_isdst = -1; // Daylight saving time information is not available
    return tm;
}
