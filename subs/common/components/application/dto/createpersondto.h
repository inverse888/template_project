#ifndef APPLICATION_CREATEPERSONDTO_H
#define APPLICATION_CREATEPERSONDTO_H

#include <string>

namespace application::dto {

/*!
 * \brief Person data passed between the application layer and adapters.
 */
struct CreatePersonDTO
{
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::string email;
};

} // namespace application::dto

#endif // APPLICATION_CREATEPERSONDTO_H
