-- gr1_f_luce.lua
-- Called by a sequence of Lucemon: sets off five explosion effects one after another in a line across the arena. The
-- call name (bom1 to bom6) picks one of three rows or three columns.
if be:MDLisCallName("bom1") == 1 then
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-55.0,10.0,25.0>/V<0.0,0.0,0.0>/SQ_BOM", 40)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-25.0,10.0,25.0>/V<0.0,0.0,0.0>/SQ_BOM", 48)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<0.0,10.0,25.0>/V<0.0,0.0,0.0>/SQ_BOM", 56)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<25.0,10.0,25.0>/V<0.0,0.0,0.0>/SQ_BOM", 64)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<55.0,10.0,25.0>/V<0.0,0.0,0.0>/SQ_BOM", 72)
elseif be:MDLisCallName("bom2") == 1 then
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-55.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_BOM", 40)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-25.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_BOM", 48)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<0.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_BOM", 56)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<25.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_BOM", 64)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<55.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_BOM", 72)
elseif be:MDLisCallName("bom3") == 1 then
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-55.0,10.0,-25.0>/V<0.0,0.0,0.0>/SQ_BOM", 40)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-25.0,10.0,-25.0>/V<0.0,0.0,0.0>/SQ_BOM", 48)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<0.0,10.0,-25.0>/V<0.0,0.0,0.0>/SQ_BOM", 56)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<25.0,10.0,-25.0>/V<0.0,0.0,0.0>/SQ_BOM", 64)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<55.0,10.0,-25.0>/V<0.0,0.0,0.0>/SQ_BOM", 72)
elseif be:MDLisCallName("bom4") == 1 then
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-25.0,10.0,-55.0>/V<0.0,0.0,0.0>/SQ_BOM", 40)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-25.0,10.0,-25.0>/V<0.0,0.0,0.0>/SQ_BOM", 48)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-25.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_BOM", 56)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-25.0,10.0,25.0>/V<0.0,0.0,0.0>/SQ_BOM", 64)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<-25.0,10.0,55.0>/V<0.0,0.0,0.0>/SQ_BOM", 72)
elseif be:MDLisCallName("bom5") == 1 then
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<0.0,10.0,-55.0>/V<0.0,0.0,0.0>/SQ_BOM", 40)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<0.0,10.0,-25.0>/V<0.0,0.0,0.0>/SQ_BOM", 48)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<0.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_BOM", 56)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<0.0,10.0,25.0>/V<0.0,0.0,0.0>/SQ_BOM", 64)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<0.0,10.0,55.0>/V<0.0,0.0,0.0>/SQ_BOM", 72)
elseif be:MDLisCallName("bom6") == 1 then
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<25.0,10.0,-55.0>/V<0.0,0.0,0.0>/SQ_BOM", 40)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<25.0,10.0,-25.0>/V<0.0,0.0,0.0>/SQ_BOM", 48)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<25.0,10.0,0.0>/V<0.0,0.0,0.0>/SQ_BOM", 56)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<25.0,10.0,25.0>/V<0.0,0.0,0.0>/SQ_BOM", 64)
    be:sd("MODELCTRL", "x_035frunn01a", -2, "GENERATE", "f_luce/I<0>/V<25.0,10.0,55.0>/V<0.0,0.0,0.0>/SQ_BOM", 72)
end
