#ifndef CONVERTER_H
#define CONVERTER_H

#include <QString>

class Converter
{
public:
    enum class Category { Length, Mass, Temperature };

    static double convert(double value,
                          Category category,
                          const QString& fromUnit,
                          const QString& toUnit);

private:
    static double toBase(double value, Category category, const QString& unit);
    static double fromBase(double value, Category category, const QString& unit);
};

#endif
