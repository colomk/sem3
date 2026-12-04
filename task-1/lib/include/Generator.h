#pragma once

namespace miit::algebra
{
    /** @brief Базовый класс генераторов целых чисел. */
    class Generator
    {
    public:
        virtual ~Generator();
        /** @brief Получить очередное значение. */
        virtual int generate() = 0;
    };
}
