-- n_vmon_02.lua
-- A talk with Veemon (n_vmon), numbered 02 although the start script places only copies 0 and 1: opens the talk
-- window, shows two pages one after the other and closes it again. It offers no choice and sets no flag.
funcOpenMessage("talk", "n_vmon", "ブイモン")
funcOneMessage(mswk61752)
funcOneMessage(mswk61753)
funcCloseMessage("talk", "n_vmon", "ブイモン")
be:DMrun()
