-- n_digilfm_04.lua
-- Talk with the Digi-Elf who gives the quest Captive Dungeon, called when a player talks to copy 4 of n_digilfm. At
-- most two may play, and player 1 needs 25, 35 or 45 cards by difficulty; only he can take or stop the quest. Once
-- flag 387 (middle of the quest) is on, player 1 gets the reward scene and flag 418 (reward given) is set.

-- Flags 931, 932, 933 stand for the difficulty normal, hard, very hard. They are worked out anew at each talk.
be:FLGset(931, 0)
be:FLGset(932, 0)
be:FLGset(933, 0)
if be:SYSgetDifficulty() == 2 then
    be:FLGset(933, 1)
elseif be:SYSgetDifficulty() == 1 then
    be:FLGset(932, 1)
else
    be:FLGset(931, 1)
end
-- Flags 925, 926, 927: player 1 has at least 25, 35, 45 cards, the number needed on normal, hard, very hard.
be:FLGset(925, 0)
if be:SYSctlCardFolder("KAZU", 0) >= 25 then
    be:FLGset(925, 1)
end
be:FLGset(926, 0)
if be:SYSctlCardFolder("KAZU", 0) >= 35 then
    be:FLGset(926, 1)
end
be:FLGset(927, 0)
if be:SYSctlCardFolder("KAZU", 0) >= 45 then
    be:FLGset(927, 1)
end
-- Flag 934: the one who talks is player 1, whom the Digi-Elf calls the leader.
be:FLGset(934, 0)
if g_messPlayerNo == 0 then
    be:FLGset(934, 1)
end
-- Flag 936: at most two players are in the game.
be:FLGset(936, 0)
if be:SYSgetPlayerNinzu() <= 2 then
    be:FLGset(936, 1)
end
-- Normal difficulty from here on. Flag 92 on: this Digi-Elf stands in the lobby. Too few cards: he wants nothing to
-- do with the player. Flag 3: Death Valley's boss is beaten.
if be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10270 = "TALKFONT02/font00/I<222>"
        funcOneMessage(mswk10270)
        mswk10271 = "TALKFONT02/font00/I<223>"
        funcOneMessage(mswk10271)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Enough cards, at most two players, reward not yet given (418), middle of the quest not reached (387).
elseif be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 1 and be:FLGisOn(936) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    -- No quest in progress (409 off): he asks for his lost Booster Pack, and bML01022 asks whether to take the quest.
    if be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10272 = "TALKFONT02/font00/I<224>"
        funcOneMessage(mswk10272)
        mswk10273 = "TALKFONT02/font00/I<225>"
        funcOneMessage(mswk10273)
        mswk10274 = "TALKFONT02/font00/I<226>"
        funcOneMessage(mswk10274)
        mswk10275 = "TALKFONT02/font00/I<227>"
        funcOneMessage(mswk10275)
        mswk10276 = "TALKFONT02/font00/I<228>"
        funcOneMessage(mswk10276)
        mswk10277 = "TALKFONT02/font00/I<229>"
        funcOneMessage(mswk10277)
        be:DMsetLua("bML01022.lua")
        be:DMrun()
    -- Another quest is in progress (379 is Captive Dungeon under way): same request, then bML01023 asks whether to
    -- start this one.
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(379) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10278 = "TALKFONT02/font00/I<224>"
        funcOneMessage(mswk10278)
        mswk10279 = "TALKFONT02/font00/I<225>"
        funcOneMessage(mswk10279)
        mswk10280 = "TALKFONT02/font00/I<226>"
        funcOneMessage(mswk10280)
        mswk10281 = "TALKFONT02/font00/I<227>"
        funcOneMessage(mswk10281)
        mswk10282 = "TALKFONT02/font00/I<228>"
        funcOneMessage(mswk10282)
        mswk10283 = "TALKFONT02/font00/I<229>"
        funcOneMessage(mswk10283)
        be:DMsetLua("bML01023.lua")
        be:DMrun()
    -- Captive Dungeon itself is under way: bML01024 asks whether to stop it.
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(379) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10284 = "TALKFONT02/font00/I<230>"
        funcOneMessage(mswk10284)
        be:DMsetLua("bML01024.lua")
        be:DMrun()
    -- Not player 1: he asks to have the leader brought to him.
    elseif be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10285 = "TALKFONT02/font00/I<231>"
        funcOneMessage(mswk10285)
        mswk10286 = "TALKFONT02/font00/I<232>"
        funcOneMessage(mswk10286)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The reward has been given (418): he only gives thanks for the help.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 1 and be:FLGisOn(418) == 1 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10287 = "TALKFONT02/font00/I<233>"
        funcOneMessage(mswk10287)
        mswk10288 = "TALKFONT02/font00/I<234>"
        funcOneMessage(mswk10288)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- Back from the quest (387 on): treasure04 gives player 1 the reward; anybody else is asked to bring the leader.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10289 = "TALKFONT02/font00/I<235>"
        funcOneMessage(mswk10289)
        be:DMsetLua("treasure04.lua")
        be:DMrun()
        be:FLGset(418, 1)
        -- Clears flag 0 three times, which has no further effect. The hard and very hard branches do not do it; the
        -- reason is not known.
        be:FLGset(0, 0)
        be:FLGset(0, 0)
        be:FLGset(0, 0)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10290 = "TALKFONT02/font00/I<236>"
        funcOneMessage(mswk10290)
        mswk10291 = "TALKFONT02/font00/I<237>"
        funcOneMessage(mswk10291)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- More than two players: he begins to speak of the matter, then puts it off to a more private place.
elseif be:FLGisOn(931) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(925) == 1 and be:FLGisOn(936) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10292 = "TALKFONT02/font00/I<238>"
        funcOneMessage(mswk10292)
        mswk10293 = "TALKFONT02/font00/I<239>"
        funcOneMessage(mswk10293)
        mswk10294 = "TALKFONT02/font00/I<240>"
        funcOneMessage(mswk10294)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The same talks again for hard difficulty (932), with 35 cards needed (926).
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10295 = "TALKFONT02/font00/I<222>"
        funcOneMessage(mswk10295)
        mswk10296 = "TALKFONT02/font00/I<223>"
        funcOneMessage(mswk10296)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 1 and be:FLGisOn(936) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10297 = "TALKFONT02/font00/I<224>"
        funcOneMessage(mswk10297)
        mswk10298 = "TALKFONT02/font00/I<225>"
        funcOneMessage(mswk10298)
        mswk10299 = "TALKFONT02/font00/I<226>"
        funcOneMessage(mswk10299)
        mswk10300 = "TALKFONT02/font00/I<227>"
        funcOneMessage(mswk10300)
        mswk10301 = "TALKFONT02/font00/I<228>"
        funcOneMessage(mswk10301)
        mswk10302 = "TALKFONT02/font00/I<229>"
        funcOneMessage(mswk10302)
        be:DMsetLua("bML01022.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(379) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10303 = "TALKFONT02/font00/I<224>"
        funcOneMessage(mswk10303)
        mswk10304 = "TALKFONT02/font00/I<225>"
        funcOneMessage(mswk10304)
        mswk10305 = "TALKFONT02/font00/I<226>"
        funcOneMessage(mswk10305)
        mswk10306 = "TALKFONT02/font00/I<227>"
        funcOneMessage(mswk10306)
        mswk10307 = "TALKFONT02/font00/I<228>"
        funcOneMessage(mswk10307)
        mswk10308 = "TALKFONT02/font00/I<229>"
        funcOneMessage(mswk10308)
        be:DMsetLua("bML01023.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(379) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10309 = "TALKFONT02/font00/I<230>"
        funcOneMessage(mswk10309)
        be:DMsetLua("bML01024.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10310 = "TALKFONT02/font00/I<231>"
        funcOneMessage(mswk10310)
        mswk10311 = "TALKFONT02/font00/I<232>"
        funcOneMessage(mswk10311)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 1 and be:FLGisOn(418) == 1 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10312 = "TALKFONT02/font00/I<233>"
        funcOneMessage(mswk10312)
        mswk10313 = "TALKFONT02/font00/I<234>"
        funcOneMessage(mswk10313)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10314 = "TALKFONT02/font00/I<235>"
        funcOneMessage(mswk10314)
        be:DMsetLua("treasure04.lua")
        be:DMrun()
        be:FLGset(418, 1)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10315 = "TALKFONT02/font00/I<236>"
        funcOneMessage(mswk10315)
        mswk10316 = "TALKFONT02/font00/I<237>"
        funcOneMessage(mswk10316)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(932) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(926) == 1 and be:FLGisOn(936) == 0 and 1 == 1 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10317 = "TALKFONT02/font00/I<238>"
        funcOneMessage(mswk10317)
        mswk10318 = "TALKFONT02/font00/I<239>"
        funcOneMessage(mswk10318)
        mswk10319 = "TALKFONT02/font00/I<240>"
        funcOneMessage(mswk10319)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- The same talks once more for very hard difficulty (933), with 45 cards needed (927).
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10320 = "TALKFONT02/font00/I<222>"
        funcOneMessage(mswk10320)
        mswk10321 = "TALKFONT02/font00/I<223>"
        funcOneMessage(mswk10321)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 1 and be:FLGisOn(936) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and be:FLGisOn(409) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10322 = "TALKFONT02/font00/I<224>"
        funcOneMessage(mswk10322)
        mswk10323 = "TALKFONT02/font00/I<225>"
        funcOneMessage(mswk10323)
        mswk10324 = "TALKFONT02/font00/I<226>"
        funcOneMessage(mswk10324)
        mswk10325 = "TALKFONT02/font00/I<227>"
        funcOneMessage(mswk10325)
        mswk10326 = "TALKFONT02/font00/I<228>"
        funcOneMessage(mswk10326)
        mswk10327 = "TALKFONT02/font00/I<229>"
        funcOneMessage(mswk10327)
        be:DMsetLua("bML01022.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(379) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10328 = "TALKFONT02/font00/I<224>"
        funcOneMessage(mswk10328)
        mswk10329 = "TALKFONT02/font00/I<225>"
        funcOneMessage(mswk10329)
        mswk10330 = "TALKFONT02/font00/I<226>"
        funcOneMessage(mswk10330)
        mswk10331 = "TALKFONT02/font00/I<227>"
        funcOneMessage(mswk10331)
        mswk10332 = "TALKFONT02/font00/I<228>"
        funcOneMessage(mswk10332)
        mswk10333 = "TALKFONT02/font00/I<229>"
        funcOneMessage(mswk10333)
        be:DMsetLua("bML01023.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 1 and be:FLGisOn(409) == 1 and be:FLGisOn(379) == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10334 = "TALKFONT02/font00/I<230>"
        funcOneMessage(mswk10334)
        be:DMsetLua("bML01024.lua")
        be:DMrun()
    elseif be:FLGisOn(934) == 0 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10335 = "TALKFONT02/font00/I<231>"
        funcOneMessage(mswk10335)
        mswk10336 = "TALKFONT02/font00/I<232>"
        funcOneMessage(mswk10336)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 1 and be:FLGisOn(418) == 1 and be:FLGisOn(387) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10337 = "TALKFONT02/font00/I<233>"
        funcOneMessage(mswk10337)
        mswk10338 = "TALKFONT02/font00/I<234>"
        funcOneMessage(mswk10338)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 1 and be:FLGisOn(418) == 0 and be:FLGisOn(387) == 1 and be:FLGisOn(3) == 0 then
    if be:FLGisOn(934) == 1 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10339 = "TALKFONT02/font00/I<235>"
        funcOneMessage(mswk10339)
        be:DMsetLua("treasure04.lua")
        be:DMrun()
        be:FLGset(418, 1)
    elseif be:FLGisOn(934) == 0 and 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10340 = "TALKFONT02/font00/I<241>"
        funcOneMessage(mswk10340)
        mswk10341 = "TALKFONT02/font00/I<237>"
        funcOneMessage(mswk10341)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(933) == 1 and be:FLGisOn(92) == 1 and be:FLGisOn(927) == 1 and be:FLGisOn(936) == 0 and be:FLGisOn(3) == 0 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10342 = "TALKFONT02/font00/I<238>"
        funcOneMessage(mswk10342)
        mswk10343 = "TALKFONT02/font00/I<239>"
        funcOneMessage(mswk10343)
        mswk10344 = "TALKFONT02/font00/I<240>"
        funcOneMessage(mswk10344)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
-- After Death Valley's boss is beaten (flag 3), at any difficulty: no quest, only his fear that the enemy will come
-- again.
elseif be:FLGisOn(3) == 1 and be:FLGisOn(92) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilfm", "デジルフ")
        mswk10345 = "TALKFONT02/font00/I<242>"
        funcOneMessage(mswk10345)
        mswk10346 = "TALKFONT02/font00/I<243>"
        funcOneMessage(mswk10346)
        funcCloseMessage("talk", "n_digilfm", "デジルフ")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
