-- hostLoad.lua
-- Sets the hardest difficulty offered on the title screen: very hard when flag 77 is on, otherwise hard when flag 711
-- is on, otherwise only normal. No script of this stage sets either flag, so what earns them is not shown here;
-- gameStart.lua also reads 711, to set or clear flag 70. What calls this file, and when, is not known.
if be:FLGisOn(77) == 1 then
    be:LISsetDifficultMax(2)
elseif be:FLGisOn(711) == 1 then
    be:LISsetDifficultMax(1)
else
    be:LISsetDifficultMax(0)
end
