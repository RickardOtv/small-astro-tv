// weblogin.h — the login page, shown in place of the web UI until a saved
// login is on the phone (WebPortal.cpp, requireAuth). Plain text, not gzip:
// %SALT% is filled in when it is sent.
#pragma once
#include <Arduino.h>

static const char WEBLOGIN_HTML[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#0e1116">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="astro tv">
<title>astro tv</title>
<link rel="icon" href="/icon.png">
<link rel="apple-touch-icon" href="/icon.png">
<link rel="manifest" href="/manifest.json">
<style>
*{box-sizing:border-box}
html,body{height:100%}
body{margin:0;font-family:system-ui,-apple-system,Segoe UI,Roboto,sans-serif;background:#0e1116;color:#e6edf3;font-size:15px;
 display:flex;align-items:center;justify-content:center;padding:env(safe-area-inset-top) 20px env(safe-area-inset-bottom);-webkit-tap-highlight-color:transparent;overflow:hidden}
body>i{position:fixed;width:2px;height:2px;background:#9aa5b4}
main{width:100%;max-width:340px;position:relative;margin-bottom:8vh}
.sky{display:flex;align-items:flex-end;justify-content:center;gap:10px;margin-bottom:18px}
.bub{background:#171c24;border-radius:12px 12px 2px 12px;padding:8px 12px;font-size:13px;font-weight:600;margin-bottom:46px}
svg{width:96px;height:114px;flex:none;animation:f 4s ease-in-out infinite}
@keyframes f{50%{transform:translateY(-6px)}}
@keyframes no{25%{transform:translateX(-8px)}75%{transform:translateX(8px)}}
h1{margin:0 0 4px;font-size:30px;font-weight:800;text-align:center}
p{margin:0 0 18px;text-align:center;color:#9aa5b4;font-size:13px}
form{background:#171c24;border-radius:20px;padding:18px;display:flex;flex-direction:column;gap:10px}
form.no{animation:no .3s}
label{font-size:12px;text-transform:uppercase;letter-spacing:.08em;color:#9aa5b4;font-weight:600}
input{width:100%;padding:12px;background:#0e1116;border:1px solid #262d38;border-radius:12px;color:#e6edf3;font-size:16px;margin-top:6px}
input:focus{outline:0;border-color:#3fb950}
button{font:inherit;font-weight:600;border:0;cursor:pointer;background:#3fb950;color:#04130a;border-radius:12px;min-height:48px;margin-top:6px}
button:disabled{opacity:.5}
@media(prefers-reduced-motion:reduce){svg,form.no{animation:none}}
</style></head>
<body>
<i style="left:8%;top:9%"></i><i style="left:22%;top:31%;background:#e6edf3"></i><i style="left:44%;top:6%;width:3px;height:3px;background:#6fe3ff"></i><i style="left:71%;top:14%;background:#3fb950"></i><i style="left:88%;top:27%;width:3px;height:3px;background:#e6edf3"></i><i style="left:14%;top:78%;background:#6fe3ff"></i><i style="left:63%;top:88%"></i><i style="left:91%;top:70%;background:#e6edf3"></i><i style="left:35%;top:93%;width:3px;height:3px"></i>
<main>
 <div class="sky"><div class="bub" id="say">Who goes there?</div><svg id="astro" viewBox="0 -3 16 19" shape-rendering="crispEdges" aria-hidden="true"></svg></div>
 <h1>astro tv</h1><p>Log in once. This device stays logged in.</p>
 <form id="f">
  <div><label for="u">User</label><input id="u" autocomplete="username" autocapitalize="none" autocorrect="off" spellcheck="false" value="admin"></div>
  <div><label for="p">Password</label><input id="p" type="password" autocomplete="current-password" autofocus></div>
  <button id="go">Open the hatch</button>
 </form>
</main>
<script>
// The password never leaves this page: it is hashed with the user and the
// device's address (the salt below) into the saved login the device expects.
var SALT='%SALT%',PAL=["#1e3c82","#3c4050","#3c8cf0","#3fb950","#5f6476","#96d2ff","#aaafbe","#e6a800","#e6e8ee","#f04646","#f08c28","#ffd23f"],WAVE='53618448183521855614b5218361184611456510a6115b6114c611837118471145741097215b7114c7118381184811458610b8114c8118e82163921859614b9218e92184a818da2182b11a3bb181c2183c11a4c3187c2199c318cc11a1d2184d11a5d2187d2129d218bd11a1e2164e11a5e618be11a4f11a5f618bf11a4g3189g3184h3189h3184i3149i314';
function sha256(s){var b=unescape(encodeURIComponent(s)),n=b.length,i,j,w=[],K=[],H=[],p=2,x=0;
 for(;x<64;p++){for(i=2;i*i<=p&&p%i;i++);if(i*i>p){if(x<8)H[x]=Math.pow(p,.5)*4294967296|0;K[x++]=Math.pow(p,1/3)*4294967296|0}}
 var m=[];for(i=0;i<n;i++)m[i>>2]|=b.charCodeAt(i)<<24-i%4*8;
 m[n>>2]|=128<<24-n%4*8;m[(n+8>>6<<4)+15]=n*8;
 var R=function(v,c){return v>>>c|v<<32-c};
 for(i=0;i<m.length;i+=16){var a=H.slice();
  for(j=0;j<64;j++){var t=j<16?m[i+j]|0:(R(w[j-2],17)^R(w[j-2],19)^w[j-2]>>>10)+w[j-7]+(R(w[j-15],7)^R(w[j-15],18)^w[j-15]>>>3)+w[j-16]|0;w[j]=t;
   var t1=a[7]+(R(a[4],6)^R(a[4],11)^R(a[4],25))+(a[4]&a[5]^~a[4]&a[6])+K[j]+t|0,
       t2=(R(a[0],2)^R(a[0],13)^R(a[0],22))+(a[0]&a[1]^a[0]&a[2]^a[1]&a[2])|0;
   a=[t1+t2|0].concat(a.slice(0,7));a[4]=a[4]+t1|0}
  for(j=0;j<8;j++)H[j]=H[j]+a[j]|0}
 return H.map(function(v){return ('0000000'+(v>>>0).toString(16)).slice(-8)}).join('')}
function $(id){return document.getElementById(id)}
(function(){for(var h='',i=0;i<WAVE.length;i+=5){var n=function(k){return parseInt(WAVE[i+k],36)};
 h+='<rect x="'+n(0)+'" y="'+(n(1)-3)+'" width="'+n(2)+'" height="'+n(3)+'" fill="'+PAL[n(4)]+'"/>'}
 $('astro').innerHTML=h})();
$('f').onsubmit=function(e){e.preventDefault();var f=$('f'),b=$('go');b.disabled=true;$('say').textContent='Checking...';
 var no=function(t){b.disabled=false;$('say').textContent=t;f.classList.remove('no');void f.offsetWidth;f.classList.add('no');$('p').select()};
 fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},
  body:JSON.stringify({key:sha256('astro:'+$('u').value+':'+$('p').value+':'+SALT).slice(0,32)})})
 .then(function(r){if(r.ok){$('say').textContent='Welcome aboard.';location.replace('/')}else no(r.status===429?'Slow down. Try again in a moment.':'That is not it. Try again.')})
 .catch(function(){no('Lost contact with the TV.')})};
</script>
</body></html>
)HTML";
