-- n_agumon_01n.lua
-- Trade talk of the second Agumon (copy 1) on normal difficulty, started when a player hits him. He looks for the
-- Strange Figurine (key item 11), then five armours and five weapons, and offers a fixed weapon or armour for the
-- first one found. If the player accepts, itemchange97.lua swaps the items and sets flag 388 (the middle of the quest
-- Trader Hall); with nothing to trade he only talks.
g_SItemDB = 0
funcOpenMessage("talk", "n_agumon", "アグモン")
-- Key item 11 is the Strange Figurine, the offering among the party's key items. He gives Beam Magnum beta for it.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61240 = "TALKFONT02/font00/I<109>"
    funcOneMessage(mswk61240)
    mswk61241 = "TALKFONT02/font00/I<131>"
    funcOneMessage(mswk61241)
    -- g_SItem... is what the player gives, g_TItem... what he gets: table and row. The item change script reads them.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 201
-- Only player 1's folder is searched (the 0). armor2 holds the boards, armor1 the cores. Beast Board alpha for
-- Slasher alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 24, 0, 0) == 1 then
    mswk61242 = "TALKFONT02/font00/I<132>"
    funcOneMessage(mswk61242)
    mswk61243 = "TALKFONT02/font00/I<133>"
    funcOneMessage(mswk61243)
    g_SItemDB = "armor2"
    g_SItemID = 24
    g_TItemDB = "weapon"
    g_TItemID = 130
-- Armor Board alpha for Hook Katar alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 21, 0, 0) == 1 then
    mswk61244 = "TALKFONT02/font00/I<117>"
    funcOneMessage(mswk61244)
    mswk61245 = "TALKFONT02/font00/I<134>"
    funcOneMessage(mswk61245)
    g_SItemDB = "armor2"
    g_SItemID = 21
    g_TItemDB = "weapon"
    g_TItemID = 180
-- Brave Core beta for Blaster Gun gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 1, 0, 0) == 1 then
    mswk61246 = "TALKFONT02/font00/I<135>"
    funcOneMessage(mswk61246)
    mswk61247 = "TALKFONT02/font00/I<136>"
    funcOneMessage(mswk61247)
    g_SItemDB = "armor1"
    g_SItemID = 1
    g_TItemDB = "weapon"
    g_TItemID = 212
-- Atlas Board alpha for Dbl Axe gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 3, 0, 0) == 1 then
    mswk61248 = "TALKFONT02/font00/I<137>"
    funcOneMessage(mswk61248)
    mswk61249 = "TALKFONT02/font00/I<116>"
    funcOneMessage(mswk61249)
    g_SItemDB = "armor2"
    g_SItemID = 3
    g_TItemDB = "weapon"
    g_TItemID = 102
-- Resist Board alpha for Denji Prince gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 39, 0, 0) == 1 then
    mswk61250 = "TALKFONT02/font00/I<138>"
    funcOneMessage(mswk61250)
    mswk61251 = "TALKFONT02/font00/I<139>"
    funcOneMessage(mswk61251)
    g_SItemDB = "armor2"
    g_SItemID = 39
    g_TItemDB = "weapon"
    g_TItemID = 87
-- Battle Hawk beta for Dyno Tooth alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 1, 0, 0) == 1 then
    mswk61252 = "TALKFONT02/font00/I<123>"
    funcOneMessage(mswk61252)
    mswk61253 = "TALKFONT02/font00/I<140>"
    funcOneMessage(mswk61253)
    g_SItemDB = "weapon"
    g_SItemID = 1
    g_TItemDB = "weapon"
    g_TItemID = 50
-- Dyno Tooth beta for Kamikiri Maru alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 51, 0, 0) == 1 then
    mswk61254 = "TALKFONT02/font00/I<141>"
    funcOneMessage(mswk61254)
    mswk61255 = "TALKFONT02/font00/I<142>"
    funcOneMessage(mswk61255)
    g_SItemDB = "weapon"
    g_SItemID = 51
    g_TItemDB = "weapon"
    g_TItemID = 75
-- Kamikiri Maru beta for Grand Blade alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 76, 0, 0) == 1 then
    mswk61256 = "TALKFONT02/font00/I<143>"
    funcOneMessage(mswk61256)
    mswk61257 = "TALKFONT02/font00/I<144>"
    funcOneMessage(mswk61257)
    g_SItemDB = "weapon"
    g_SItemID = 76
    g_TItemDB = "weapon"
    g_TItemID = 225
-- Battle Hawk gamma for Achilles Board beta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 2, 0, 0) == 1 then
    mswk61258 = "TALKFONT02/font00/I<145>"
    funcOneMessage(mswk61258)
    mswk61259 = "TALKFONT02/font00/I<146>"
    funcOneMessage(mswk61259)
    g_SItemDB = "weapon"
    g_SItemID = 2
    g_TItemDB = "armor2"
    g_TItemID = 1
-- Dyno Tooth gamma for BIT Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 52, 0, 0) == 1 then
    mswk61260 = "TALKFONT02/font00/I<147>"
    funcOneMessage(mswk61260)
    mswk61261 = "TALKFONT02/font00/I<148>"
    funcOneMessage(mswk61261)
    g_SItemDB = "weapon"
    g_SItemID = 52
    g_TItemDB = "armor2"
    g_TItemID = 33
-- Nothing he wants: two pages of talk, and the window closes.
else
    mswk61262 = "TALKFONT02/font00/I<127>"
    funcOneMessage(mswk61262)
    mswk61263 = "TALKFONT02/font00/I<128>"
    funcOneMessage(mswk61263)
    funcCloseMessage("talk", "n_agumon", "アグモン")
end
-- Something was found (g_SItemDB is no longer 0): the player chooses whether to trade.
if g_SItemDB ~= 0 then
    mswk61264 = "TALKFONT02/font01/I<71>"
    mswk61265 = "TALKFONT02/font02/I<72>"
    mswk61266 = "TALKFONT02/font00/I<129>"
    mswk61267 = "TALKFONT02/font00/I<130>"
    funcChoiceMessage(mswk61264, mswk61265)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: itemchange97.lua takes the one item and gives the other.
    be:DMcase(0)
    funcOneMessage(mswk61266)
    be:DMsetLua("itemchange97.lua")
    -- Refused: a farewell, and nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61267)
    funcCloseMessage("talk", "n_agumon", "アグモン")
    be:DMswtEnd()
end
be:DMrun()
