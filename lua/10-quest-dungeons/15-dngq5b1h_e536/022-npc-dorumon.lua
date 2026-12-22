-- n_dorumon_02.lua
-- A talk of Dorumon (number 2): opens the talk window, shows three pages and closes it. It offers no choice and sets
-- no flag.
funcOpenMessage("talk", "n_dorumon", "ドルモン")
funcOneMessage(mswk61749)
funcOneMessage(mswk61750)
funcOneMessage(mswk61751)
funcCloseMessage("talk", "n_dorumon", "ドルモン")
be:DMrun()
