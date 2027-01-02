(()=>{const policy="default-src 'none'; base-uri 'none'; child-src 'none'; connect-src https://proxy.example.com wss://proxy.example.com; font-src 'none'; form-action 'none'; frame-src 'none'; img-src 'none'; manifest-src 'none'; media-src 'none'; object-src 'none'; script-src 'unsafe-inline'; style-src 'none'; worker-src 'none'";
const applyPolicy=()=>{
 const head=document.head;if(!head)return false;
 const dns=document.createElement('meta');
 dns.httpEquiv='x-dns-prefetch-control';
 dns.content='off';
 head.insertBefore(dns,head.firstChild);
 const meta=document.createElement('meta');
 meta.httpEquiv='Content-Security-Policy';
 meta.content=policy;
 head.insertBefore(meta,head.firstChild);
 return true;
};
if(!applyPolicy()){
 const observer=new MutationObserver(()=>{if(applyPolicy())observer.disconnect()});
 observer.observe(document,{childList:true,subtree:true});
}
const lock=(object,name,value)=>{try{Object.defineProperty(object,name,{value,configurable:false,writable:false})}catch(error){}};
for(const name of ['localStorage','sessionStorage','indexedDB','caches','Worker','SharedWorker','BroadcastChannel','Audio','AudioContext','webkitAudioContext','OfflineAudioContext','webkitOfflineAudioContext','speechSynthesis','SpeechSynthesisUtterance','RTCPeerConnection','webkitRTCPeerConnection','mozRTCPeerConnection','RTCDataChannel','RTCIceGatherer','RTCSessionDescription','RTCIceCandidate','WebTransport','WebAssembly','Notification','PresentationRequest','PaymentRequest','MediaRecorder','ImageCapture','SpeechRecognition','webkitSpeechRecognition','EyeDropper','showOpenFilePicker','showSaveFilePicker','showDirectoryPicker'])lock(globalThis,name,undefined);
for(const name of ['serviceWorker','clipboard','geolocation','mediaDevices','usb','serial','hid','bluetooth','credentials','getUserMedia','webkitGetUserMedia','wakeLock','share','presentation','xr','getGamepads','storage','locks','sendBeacon','permissions'])lock(navigator,name,undefined);
lock(globalThis,'open',()=>null);
lock(globalThis,'print',()=>{});
lock(globalThis,'alert',()=>{});
lock(globalThis,'confirm',()=>false);
lock(globalThis,'prompt',()=>null);
try{Object.defineProperty(document,'cookie',{get:()=>'',set:()=>true,configurable:false})}catch(error){}
})()