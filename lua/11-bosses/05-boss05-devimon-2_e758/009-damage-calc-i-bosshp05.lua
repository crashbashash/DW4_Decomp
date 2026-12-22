-- de7_f_devl22.lua
-- Called by a sequence of the boss model f_devl22: gives Devimon back a fixed amount of HP (5.5% of his maximum, set
-- by his hit script) and updates the boss's HP bar if it is shown.
be:MDLaddHp(g_headuphp)
if be:MDLisLive("i_bosshp05", 0) == 1 then
    be:sd("METERCTRL", "bshp05", 0, "SETPERCENT", "F<" .. be:MDLgetHp() * 100 / be:MDLgetMHp() .. ">")
end
