-- n_girumon_02.lua
-- A talk of Guilmon (number 2): opens the talk window, shows two pages and closes it. It offers no choice and sets no
-- flag.
funcOpenMessage("talk", "n_girumon", "ギルモン")
funcOneMessage(mswk61743)
funcOneMessage(mswk61744)
funcCloseMessage("talk", "n_girumon", "ギルモン")
be:DMrun()
