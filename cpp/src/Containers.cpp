#include <iostream>
#include <vector>
#include <map>
using namespace std;
int main()
{
    std::string input;
    std::vector<std::string> string_list;
    std::map<std::string, std::size_t> freqs;
    while (1)
    {
        std::getline(cin, input);
        if (input == ".")
        {
            break;
        }
        else
        {
            if (++freqs[input] == 1)
            {
                string_list.push_back(input);
            }
        }
    }

    while (!string_list.empty())
    {
        cout << freqs[string_list.back()] << " x " << string_list.back() << endl;
        string_list.pop_back();
    }
    
}