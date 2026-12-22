-- gbox02.lua
-- Runs when box group 2 is finished: starts arrow shooter 0 and sets flag 148, which lets the shooter's area switch
-- it on and off from then on.
be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWERON")
be:FLGset(148, 1)
