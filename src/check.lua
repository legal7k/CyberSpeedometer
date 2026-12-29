local function test(n,f,e,d,count,all)
 calls={};onEvent(false);onEvent({speed=128,rpm=8000,night=n,fuel=f,health=e,damage=d,door=all,flat=all});tick(.06);draw()
 assert(#calls==count,#calls)
 for _,a in ipairs(calls) do assert(a[2]>0 and a[3]>0 and a[2]+a[4]<w and a[3]+a[5]<h)end
end
for _,s in ipairs({2/3,1,4/3,2}) do
 w=1920*s;h=1080*s
 for _,n in ipairs({true,false}) do
 test(n,100,99,1,27)
 assert(calls[6][7]>.9 and calls[7][7]==.075 and calls[10][9]==1 and calls[26][9]==1)
 test(n,50,65,35,28)
 assert(calls[28][7]==.39 and calls[22][9]>.5 and calls[23][9]==.19)
 test(n,0,15,85,31,true)
 assert(calls[18][9]==.19 and calls[28][7]==.04 and calls[29][7]==.04)
 for i=28,30 do assert(calls[i][2]<calls[i+1][2]) end
 assert(calls[28][1]==(n and "CyberSpeedometer/v25/32.png" or "CyberSpeedometer/v25/46.png"))
 test(n,-1,100,0,16)
 status="ringing";test(n,0,0,100,0);status="idle"
 end
end
local button
vise.input={pad_is_down=function(key)return key==button end}
local function frame(r)
 calls={};onEvent({speed=45,night=false,rpm=r,health=100,fuel=80});tick(.04);draw()
end
frame(800);frame(800)
for _,key in ipairs({"DPAD_UP","DPAD_DOWN","DPAD_LEFT","DPAD_RIGHT"}) do
 onEvent(false);button=key;frame(4334);assert(#calls>0 and calls[7][9]==.12)
 frame(2400);assert(calls[10][9]==.12)
 for i=1,5 do frame(800) end
 assert(#calls==0)
 button=nil
 for i=1,6 do frame(800) end
 assert(#calls>0 and calls[10][9]==.12)
end


