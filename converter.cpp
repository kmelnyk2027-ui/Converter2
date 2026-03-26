#include "converter.h"
#include <QMap>

double Converter::convert(double value, Category category,
                          const QString& fromUnit, const QString& toUnit)
{
    double base = toBase(value, category, fromUnit);
    return fromBase(base, category, toUnit);
}

double Converter::toBase(double value, Category category, const QString& unit)
{
    switch (category) {
    case Category::Length: {
        QMap<QString, double> factors{
            {"meters (m)", 1.0},
            {"kilometers (km)", 1000.0},
            {"miles (mi)", 1609.344},
            {"feet (ft)", 0.3048},
            {"inches (in)", 0.0254}
        };
        return value * factors.value(unit, 1.0);
    }
    case Category::Mass: {
        QMap<QString, double> factors{
            {"kilograms (kg)", 1.0},
            {"pounds (lb)", 0.45359237},
            {"ounces (oz)", 0.028349523125}
        };
        return value * factors.value(unit, 1.0);
    }
    case Category::Temperature: {
        if (unit == "Celsius (°C)")
            return value;
        if (unit == "Fahrenheit (°F)")
            return (value - 32.0) * 5.0 / 9.0;
        if (unit == "Kelvin (K)")
            return value - 273.15;
        return value;
    }
    }
    return value;
}

double Converter::fromBase(double value, Category category, const QString& unit)
{
    switch (category) {
    case Category::Length: {
        QMap<QString, double> factors{
            {"meters (m)", 1.0},
            {"kilometers (km)", 0.001},
            {"miles (mi)", 1.0 / 1609.344},
            {"feet (ft)", 1.0 / 0.3048},
            {"inches (in)", 1.0 / 0.0254}
        };
        return value * factors.value(unit, 1.0);
    }
    case Category::Mass: {
        QMap<QString, double> factors{
            {"kilograms (kg)", 1.0},
            {"pounds (lb)", 1.0 / 0.45359237},
            {"ounces (oz)", 1.0 / 0.028349523125}
        };
        return value * factors.value(unit, 1.0);
    }
    case Category::Temperature: {
        if (unit == "Celsius (°C)")
            return value;
        if (unit == "Fahrenheit (°F)")
            return value * 9.0 / 5.0 + 32.0;
        if (unit == "Kelvin (K)")
            return value + 273.15;
        return value;
    }
    }
    return value;
}
