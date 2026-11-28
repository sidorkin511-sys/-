#pragma once
// ============================================================================
// ВАРИАНТ: ROMI / ROAS (маркетинговая эффективность).
//
// Это ПРИМЕР реализации. Студент создаёт свой файл variant_mine.hpp
// по этому образцу и меняет только формулы в calculate().
//
// ВАЖНО: имя namespace должно остаться TaskVariant — так работает task.hpp.
// ============================================================================

#include <string>
#include <cmath>
#include "../../json.hpp"

namespace TaskVariant {

    // ------------------------------------------------------------------------
    // Структура входных данных. Соответствует полям JSON-запроса.
    // ------------------------------------------------------------------------
    struct Input {
        double total_assets;            // Общие активы
        double equity;                  // Собственный капитал
        double long_term_liabilities;   // Долгосрочные обязательства
        double short_term_liabilities;  // Краткосрочные обязательства
        double current_assets;          // Оборотные активы
    };

    // ------------------------------------------------------------------------
    // Структура выходных данных. Соответствует полям JSON-ответа.
    // ------------------------------------------------------------------------
    struct Output {
        double autonomy_ratio;              // Коэффициент автономии
        double financial_dependency_ratio;  // Коэффициент финансовой зависимости
        double financial_stability_ratio;   // Коэффициент финансовой устойчивости
        double current_ratio;               // Коэффициент текущей ликвидности
    };

    // ------------------------------------------------------------------------
    // Проверка входных данных.
    // Возвращает "" если всё ок, иначе — текст ошибки.
    // ------------------------------------------------------------------------
    inline std::string validate(const Input& in) {
        if (in.total_assets <= 0)
            return "Общие активы должны быть больше нуля";

        if (in.equity == 0)
            return "Собственный капитал равен нулю: невозможно рассчитать коэффициент финансовой зависимости";

        if (in.long_term_liabilities < 0)
            return "Долгосрочные обязательства не могут быть отрицательными";

        if (in.short_term_liabilities <= 0)
            return "Для расчёта текущей ликвидности краткосрочные обязательства должны быть больше нуля";

        if (in.current_assets < 0 || in.current_assets > in.total_assets)
            return "Оборотные активы должны быть от нуля до величины общих активов";

        double balance = in.equity + in.long_term_liabilities + in.short_term_liabilities;

        if (std::abs(in.total_assets - balance) > 0.01)
            return "Баланс не сходится: активы должны равняться сумме капитала и обязательств";

        return "";
    }
    

    // ------------------------------------------------------------------------
    // Основные расчёты. Здесь студент меняет формулы под свой вариант.
    // ------------------------------------------------------------------------
    inline Output calculate(const Input& in) {
        Output out{};

        out.autonomy_ratio = in.equity / in.total_assets;
        out.financial_dependency_ratio = in.total_assets / in.equity;
        out.financial_stability_ratio = (in.equity + in.long_term_liabilities) / in.total_assets;
        out.current_ratio = in.current_assets / in.short_term_liabilities;

        return out;
    }

    // ------------------------------------------------------------------------
    // Разбор JSON-тела запроса в Input.
    // Достаём числа по ключам. Простой парсер подходит для плоских JSON.
    // ------------------------------------------------------------------------
    inline Input parse(const std::string& body) {
        Input in{};

        auto get_d = [&](const std::string& key) -> double {
            auto p = body.find("\"" + key + "\"");
            if (p == std::string::npos) return 0.0;
            p = body.find(':', p);
            if (p == std::string::npos) return 0.0;
            try { return std::stod(body.substr(p + 1)); }
            catch (...) { return 0.0; }
        };

        in.total_assets = get_d("total_assets");
        in.equity = get_d("equity");
        in.long_term_liabilities = get_d("long_term_liabilities");
        in.short_term_liabilities = get_d("short_term_liabilities");
        in.current_assets = get_d("current_assets");
        return in;
    }

    // ------------------------------------------------------------------------
    // Формирование JSON-ответа из Output.
    // ------------------------------------------------------------------------
    inline std::string to_json(const Output& out) {
        JObj o;
        o.num("autonomy_ratio", out.autonomy_ratio);
        o.num("financial_dependency_ratio", out.financial_dependency_ratio);
        o.num("financial_stability_ratio", out.financial_stability_ratio);
        o.num("current_ratio", out.current_ratio);
        return o.str();
    }

} // namespace TaskVariant