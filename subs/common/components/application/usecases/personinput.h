#ifndef APPLICATION_PERSONINPUT_H
#define APPLICATION_PERSONINPUT_H

#include <string>

#include "createpersondto.h"

namespace application::usecases {

/*!
 * \brief Removes leading and trailing whitespace.
 */
std::string trimmed(const std::string &value);

/*!
 * \brief Trims the typed values, checks them by the domain rules and
 *        fills \a person. Returns an empty string or the reason of failure.
 */
std::string toValidatedPerson(const std::string &lastName, const std::string &firstName,
                              const std::string &middleName, const std::string &email,
                              dto::CreatePersonDTO &person);

} // namespace application::usecases

#endif // APPLICATION_PERSONINPUT_H
