//
// Created by Lukyn on 27.11.2024.
//

#ifndef ROLE_H
#define ROLE_H

enum class Role { warrior, archer, mage };

inline const char *roleToString(const Role role) {
    switch (role) {
        case Role::warrior: return "warrior";
        case Role::archer: return "archer";
        case Role::mage: return "mage";
        default: return "unknown";
    }
}

#endif //ROLE_H
