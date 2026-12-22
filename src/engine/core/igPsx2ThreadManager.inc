namespace Gap {
namespace Core {

void igThreadManager::arkRegisterUser() {
    userRegister();
}

void igThreadManager::_classDestructor() {
    userUnregister();
}
}
}

