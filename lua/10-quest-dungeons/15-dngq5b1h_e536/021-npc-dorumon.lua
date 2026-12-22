-- n_dorumon_01.lua
-- A talk of Dorumon (number 1): opens the talk window, shows two pages and closes it. It offers no choice and sets no
-- flag.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61745)
funcOneMessage(mswk61746)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
