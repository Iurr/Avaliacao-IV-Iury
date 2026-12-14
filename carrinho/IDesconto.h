#pragma once

class IDesconto {
public:
    virtual ~IDesconto() = default;

    virtual void aplicarDesconto() = 0;
};
