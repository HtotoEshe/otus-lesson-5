#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

class IStatistics {
public:
    virtual ~IStatistics() {}

    virtual void update(double next) = 0;
    virtual double eval() const = 0;
    virtual const char* name() const = 0;
};

class Min : public IStatistics {
public:
    Min()
            : m_min{std::numeric_limits<double>::min()} {}

    void update(double next) override {
        if (next < m_min) {
            m_min = next;
        }
    }

    double eval() const override { return m_min; }

    const char* name() const override { return "min"; }

private:
    double m_min;
};

class Max : public IStatistics {
public:
    Max()
            : m_max{std::numeric_limits<double>::min()} {}

    void update(double next) override {
        if (next > m_max) {
            m_max = next;
        }
    }

    double eval() const override { return m_max; }

    const char* name() const override { return "max"; }

private:
    double m_max;
};

class Mean : public IStatistics {
public:
    Mean()
            : m_sum{0}
            , m_count{0} {}
    virtual ~Mean() = default;
    void update(double next) override {
        m_sum += next;
        m_count++;
    }

    double eval() const override { return m_sum / m_count; }

    const char* name() const override { return "mean"; }

private:
    double m_sum;
    size_t m_count;
};

class Std : public Mean {
public:
    Std()
            : Mean()
            , m_values{} {}
    ~Std() = default;
    void update(double next) override {
        Mean::update(next);
        m_values.push_back(next);
    }

    double eval() const override {
        const auto mean = Mean::eval();
        double sq_dev_sum = 0;
        for (const auto& it : m_values) {
            sq_dev_sum += pow((it - mean), 2);
        }
        const double disp = sq_dev_sum / m_values.size();

        return sqrt(disp);
    }

    const char* name() const override { return "Std"; }

private:
    std::vector<double> m_values;
};

int main() {
    const size_t statistics_count = 4;
    IStatistics* statistics[statistics_count];

    statistics[0] = new Min{};
    statistics[1] = new Max{};
    statistics[2] = new Mean{};
    statistics[3] = new Std{};

    double val = 0;
    while (std::cin >> val) {
        for (size_t i = 0; i < statistics_count; ++i) {
            statistics[i]->update(val);
        }
    }

    // Handle invalid input data
    if (!std::cin.eof() && !std::cin.good()) {
        std::cerr << "Invalid input data\n";
        return 1;
    }

    // Print results if any
    for (size_t i = 0; i < statistics_count; ++i) {
        std::cout << statistics[i]->name() << " = " << statistics[i]->eval()
                  << std::endl;
    }

    // Clear memory - delete all objects created by new
    for (size_t i = 0; i < statistics_count; ++i) {
        delete statistics[i];
    }

    return 0;
}