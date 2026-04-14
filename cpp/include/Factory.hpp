#ifndef ILRD_RD175_FACTPRY_HPP
#define ILRD_RD175_FACTPRY_HPP

// #include <cstdlib> /* size_t */
// #include <cstring> /* strcpy */
// #include <cassert> /*  assert  */
// #include <iostream>
#include "Handleton.hpp"
#include <map>
#include <memory>
#include <stdexcept>
namespace ilrd
{
// Factory minimal API - C++98
template <class BASE, class KEY, class CREATE_FNC = std::shared_ptr<BASE>(*)()>
class Factory
{
public:
    void Add(const KEY& key, const CREATE_FNC& creator);
    std::shared_ptr<BASE> Create(const KEY& key) const;

private:
    std::map<KEY, CREATE_FNC> m_creators;
    friend class Handleton<Factory<KEY, BASE, CREATE_FNC>>;
 
};

template <class BASE, class KEY, class CREATE_FNC>
void Factory<BASE, KEY, CREATE_FNC>::Add(const KEY& key,const CREATE_FNC& creator)
{
    m_creators.insert_or_assign(key, creator);
}

template <class BASE, class KEY, class CREATE_FNC>
std::shared_ptr<BASE> Factory<BASE, KEY, CREATE_FNC>::Create(const KEY& key) const
{
    typename std::map<KEY, CREATE_FNC>::const_iterator it = m_creators.find(key);
    if (m_creators.end() == it)
    {
        throw std::runtime_error("Factory::Create: Key not found");
    }

    return it->second();

}


} // namespace ilrd
#endif // ILRD_RD175_FACTPRY_HPP