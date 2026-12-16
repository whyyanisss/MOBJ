#include <string>
#ifndef WALLET_H
#define WALLET_H

// À compléter

namespace training
{
    class Wallet
    {
    public:
        Wallet();
        Wallet(std::string &owner, double solde_initale);
        Wallet(const Wallet &w);

        ~Wallet();

        const std::string getOwner();
        double getBalance();

    private:
        std::string owner_;
        double balance_;
    };
}

#endif