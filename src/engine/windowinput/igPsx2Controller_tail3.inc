namespace Gap {
namespace Display {

/* slot 36 of igPsx2Controller: set the _attachedWindow reference (+32). Reference-counted
 * assignment: retain the new object, release the old one (destroying it when its 23-bit count
 * reaches zero), then store the new one. */
void igPsx2Controller::setWindow(igWindow *window)
{
    _attachedWindow = window;
}

void igPsx2Controller::setId(unsigned short id)
{
    _id = id;
}
}
}

