-- wh1_e_mecha4.lua
-- Runs when the boss Mecha4 runs into a wall during its attack SQ_ATCK2: that same Mecha4 goes on with its attack
-- SQ_ATCK5. Its other wall script, wh2_e_mecha4.lua, plays the switch-off sequence SQ_SWOF instead. What SQ_ATCK5
-- looks like is not known from the scripts.
local infoName = be:MDLgetInfoName()
local ramNo = be:MDLgetRamNo()
be:sd("MODELCTRL", infoName, ramNo, "SQ_ATCK5")
