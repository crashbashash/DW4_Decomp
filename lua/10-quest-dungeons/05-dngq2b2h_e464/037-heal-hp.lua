-- matc01.lua
-- Healing place that restores the HP of players who step on it. It works only on difficulty 2; on any other
-- difficulty the area is switched off.
if be:SYSgetDifficulty() ~= 2 then
    be:MATsetRun(0)
else
    funcHealGate("HP", "g_dhphealeffect", 0)
end
