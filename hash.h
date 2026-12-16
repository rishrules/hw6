#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
      // Add your code here
      unsigned long long w[5] = {0};
      unsigned long long power = 1;
      int g = 4;
      int c = 0;
      for (int i = static_cast<int>(k.size()) - 1; i >= 0; --i){
        w[g] += letterDigitToNumber(k[i]) * power;
        power *= 36;
        ++c;
        if (c == 6){
          --g;
          c = 0; power = 1;
        }
      }
      unsigned long long hash = 0;
      for (int j = 0; j < 5; j++){
        hash += static_cast<unsigned long long>(rValues[j]) * w[j];
      }
      return static_cast<HASH_INDEX_T>(hash);

    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
      // Add code here or delete this helper function if you do not want it
      letter = std::tolower(letter);//converting if upper case letter to lower case
      if (letter >= 'a' && letter <= 'z'){
        return letter - 'a';
      }
      else if (letter >= '0' && letter <= '9'){
        return static_cast<int>(letter) - 22;
      }

      return 0;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
