-- matt04.lua
-- Switches damage floors 15 to 23 on when a player enters the area and off when it is left. Floors 17, 18, 20 and 21
-- follow the others five seconds later, both on and off.
if be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "g_ddamagefloor", 15, "SETLABEL", "SQ_WAIT/ON2")
    be:sd("MODELCTRL", "g_ddamagefloor", 16, "SETLABEL", "SQ_WAIT/ON2")
    be:sd("MODELCTRL", "g_ddamagefloor", 22, "SETLABEL", "SQ_WAIT/ON2")
    be:sd("MODELCTRL", "g_ddamagefloor", 23, "SETLABEL", "SQ_WAIT/ON2")
    be:sd("MODELCTRL", "g_ddamagefloor", 19, "SETLABEL", "SQ_WAIT/ON3")
    be:sd("MODELCTRL", "g_ddamagefloor", 17, "SETLABEL", "SQ_WAIT/ON2", 300)
    be:sd("MODELCTRL", "g_ddamagefloor", 18, "SETLABEL", "SQ_WAIT/ON2", 300)
    be:sd("MODELCTRL", "g_ddamagefloor", 20, "SETLABEL", "SQ_WAIT/ON2", 300)
    be:sd("MODELCTRL", "g_ddamagefloor", 21, "SETLABEL", "SQ_WAIT/ON2", 300)
else
    be:sd("MODELCTRL", "g_ddamagefloor", 15, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_ddamagefloor", 16, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_ddamagefloor", 22, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_ddamagefloor", 23, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_ddamagefloor", 19, "SETLABEL", "SQ_WAIT/OFF")
    be:sd("MODELCTRL", "g_ddamagefloor", 17, "SETLABEL", "SQ_WAIT/OFF", 300)
    be:sd("MODELCTRL", "g_ddamagefloor", 18, "SETLABEL", "SQ_WAIT/OFF", 300)
    be:sd("MODELCTRL", "g_ddamagefloor", 20, "SETLABEL", "SQ_WAIT/OFF", 300)
    be:sd("MODELCTRL", "g_ddamagefloor", 21, "SETLABEL", "SQ_WAIT/OFF", 300)
end
