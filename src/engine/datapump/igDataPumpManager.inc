namespace Gap {
namespace Utils {

bool igDataPumpManager::update(long long time) {
    for (int i = 0, count = _dataPumpList->getCount(); i < count; i++) {
        _dataPumpList->get(i)->update(time);
    }
    return 1;
}

int igDataPumpManager::appendList(igDataPumpList *list) {
    for (int i = 0, count = list->getCount(); i < count; i++) {
        _dataPumpList->append(list->get(i));
    }
    return 1;
}

int igDataPumpManager::appendInfo(igDataPumpInfo *info) {
    appendList(info->getList());
    return 1;
}
}
}
