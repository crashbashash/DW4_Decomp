namespace Gap {
namespace Utils {

igDataPumpList *igDataPumpInfo::getList()
{
    return _dataPumpList;
}

int igDataPumpInfo::append(igDataPump *pump) {
    _dataPumpList->append(pump);
    return 1;
}
}
}
