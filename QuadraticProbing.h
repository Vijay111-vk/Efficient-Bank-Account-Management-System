#ifndef QUADRATICPROBING_H
#define QUADRATICPROBING_H

#include "BaseClass.h"
#include <iostream>

class QuadraticProbing : public BaseClass {
public: 
    QuadraticProbing(){
        for(int i=0; i<200019; i++){
            Account a;
            a.balance=-2; 
            a.id="";
            bankStorage1d.push_back(a);
        }  
    } 
    void createAccount(std::string id, int count) override;
    std::vector<int> getTopK(int k) override;
    int getBalance(std::string id) override;
    void addTransaction(std::string id, int count) override;
    bool doesExist(std::string id) override;
    bool deleteAccount(std::string id) override;
    int databaseSize() override;
    int hash(std::string id) override;
    void mergeSort(std::vector<int>& arr, int left, int right);
    void merge(std::vector<int>& arr, int left, int middle, int right);
    void mergSort(std::vector<int>& arr);

private:

    // Other data members and functions specific to Quadratic Probing
};

#endif // QUADRATICPROBING_H
