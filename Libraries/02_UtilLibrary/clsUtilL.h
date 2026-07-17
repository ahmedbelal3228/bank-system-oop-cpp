#pragma once

#include <string>

#include <vector>

class clsUtil
{

public:
    clsUtil();

    static std::string num2Words(long long num, std::string sep = " ")
    {
        if (num == 0)
            return "";

        if (num >= 1 && num <= 19)
        {
            std::string arr[] = {"", "One", "Two", "Three", "Four", "Five", "Six",
                                 "Seven", "Eight", "Nine", "Ten", "Eleven", "Twelve",
                                 "Thirteen", "Fourteen", "Fifteen", "Sixteen",
                                 "Seventeen", "Eighteen", "Nineteen"};

            return arr[num];
        }

        if (num >= 20 && num <= 99)

        {
            std::string arr[] = {"", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};
            return arr[num / 10] + " " + num2Words(num % 10);
        }

        if (num >= 100 && num <= 199)
        {
            return "One Hundred " + num2Words(num % 100);
        }

        if (num >= 200 && num <= 999)
        {
            return num2Words(num / 100) + " Hundred " + num2Words(num % 100);
        }

        if (num >= 10000 && num <= 99999)
        {
            return num2Words(num / 1000) + " Thousand " + sep + num2Words(num % 1000);
        }

        if (num >= 100000 && num <= 999999)
        {
            return num2Words(num / 1000) + " Thousand " + sep + num2Words(num % 1000);
        }

        if (num >= 1000000 && num <= 999999999)
        {
            return num2Words(num / 1000000) + " Million " + sep + num2Words(num % 1000000);
        }

        if (num >= 1000000000 && num <= 999999999999)
        {
            return num2Words(num / 1000000000) + " Billion " + sep + num2Words(num % 1000000000);
        }
        return "";
    }
};