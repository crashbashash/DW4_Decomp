namespace Gap {
namespace Core {

void igMedia::arkRegisterUser() {
    userRegister();
}

void igMedia::_classDestructor() {
    userUnregister();
}
}
}

