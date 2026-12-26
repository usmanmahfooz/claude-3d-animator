/* Compact visual explorer. The first view downloads one still-image texture,
   a small search index, and the manifest. No video or GIF is requested until
   one is chosen or the visitor explicitly enters the studio. */
(() => {
 'use strict';
 const $=s=>document.querySelector(s), $$=s=>[...document.querySelectorAll(s)];
 const canvas=$('#atlas-canvas'),ctx=canvas.getContext('2d',{alpha:true}),stage=$('#atlas-stage');
 const prefers=matchMedia('(prefers-reduced-motion: reduce)'),coarsePointer=matchMedia('(pointer: coarse)');
 const atlas=new Image();atlas.fetchPriority='high';atlas.src='gallery/quick-atlas.webp';
 const groupsMap={Cinematography:'Cinematic',Architecture:'Cinematic',Atmosphere:'Cinematic',Materials:'Handcrafted',Textile:'Handcrafted',Paper:'Handcrafted',Print:'Drawing & print',Optics:'Light & glass',Graphics:'Graphic design',Nature:'Naturalistic',Painting:'Painterly',Science:'Scientific imaging',Puppetry:'Puppets & models',Sculpture:'Sculpture & relief',Surrealism:'Surreal'};
 // The source stills are the original 544x306 MIT-licensed reference frames,
 // pinned to the exact version used by the repo. They are requested on demand
 // only for genuinely enlarged tiles; medium sheets are hosted locally.
 const SOURCE='https://raw.githubusercontent.com/petergpt/cpp-3d-styles/21d98c164488e72c8a36d21b4824247d39ea9118/skills/code-to-video-cpp/library/stills/';
 const lod=new Map(),requested=new Map();let inflight=0,clock=0,lodTimer=null,lodSettled=true;
 function requestLOD(key,url,weight){const present=lod.get(key);if(present){present.last=clock;return present.ready?present.img:null}if(!lodSettled)return null;let pending=requested.get(key);if(!pending||pending.weight<weight)requested.set(key,{key,url,weight});return null}
 function pumpLOD(){for(const item of [...requested.values()].sort((a,b)=>b.weight-a.weight)){if(inflight>=5)break;if(lod.has(item.key))continue;const img=new Image();img.crossOrigin='anonymous';img.decoding='async';img.fetchPriority='low';let rec={img,ready:false,last:clock};lod.set(item.key,rec);inflight++;img.onload=()=>{rec.ready=true;inflight--;invalidate()};img.onerror=()=>{rec.failed=true;inflight--;invalidate()};img.src=item.url}requested.clear();let high=[...lod.entries()].filter(([k,v])=>k.startsWith('h')&&v.ready).sort((a,b)=>a[1].last-b[1].last);while(high.length>96){const [key]=high.shift();lod.delete(key)}}
 const pad=n=>String(n).padStart(3,'0');
 function lodSpec(n,bw,bh,x,y,circle){
   let p=pos(n),spec=loaded?{img:atlas,x:p.x,y:p.y,w:48,h:27}:null;
   if(zoom<=1.15&&filtered.length>60)return spec;
   const resolution=(circle?bw*1.5:bw)*dpr,priority=resolution+Math.max(0,100-Math.hypot(x-w/2,y-h/2)*.2);
   if(resolution>50){const base=Math.floor((n-1)/90)*90+1,i=(n-1)%90,img=requestLOD('m'+base,'gallery/thumbs/'+pad(base)+'-'+pad(base+89)+'.webp',priority*.65);if(img)spec={img,x:i%6*192,y:Math.floor(i/6)*108,w:192,h:108}}
   if(resolution>175){const img=requestLOD('h'+n,SOURCE+n+'.webp',priority);if(img)spec={img,x:0,y:0,w:544,h:306}}
   return spec;
 }
 const golden=Math.PI*(3-Math.sqrt(5)), names=['globe','bubbles','drift','grid'];
 let rows=Array.from({length:630},(_,i)=>[i+1,'Style '+String(i+1).padStart(3,'0'),'','','','','','','','','','','']);
 let searchReturn=null,opening=false,indexed=false,indexFailed=false,loaded=false,manifest={},saved=new Set(),active='all',view='globe',groupBy='family',chosen='',query='',filtered=rows,visible=true,running=!prefers.matches;
 const pointers=new Map();let pinch=null;
 let yaw=.4,pitch=.12,zoom=1,panX=0,panY=0,drag=null,hover=null,hit=[],labelHit=[],w=0,h=0,dpr=1,last=0,raf=0,dirty=true,t=0,mode='immersive',indexPromise;
 try{saved=new Set(JSON.parse(localStorage.getItem('animator-atlas-saved-v1')||'[]'))}catch{}
 const normal=s=>String(s??'').normalize('NFKD').replace(/\p{Diacritic}/gu,'').toLowerCase().replace(/[^\p{L}\p{N}]+/gu,' ').trim();
 const pos=n=>({x:(n-1)%21*48,y:Math.floor((n-1)/21)*27});
 const label=row=>groupBy==='family'?(groupsMap[row[2]]||row[2]||'Visual styles'):row[groupBy==='mood'?5:10]||'Other';
 function matches(row,q){
   if(!q)return true;let v=normal(q).replace(/^style /,'');
   if(/^\d+$/.test(v))return +v===row[0];
   return v.split(' ').every(k=>normal(row.slice(1).join(' ')).includes(k));
 }
 function updateWorldFocus(){
   const sel=$('#atlas-world-focus'),keys=[...new Set(rows.filter(r=>(active==='all'||active==='motion'&&manifest[r[0]]?.verified===true||active==='hq'&&manifest[r[0]]?.hd_verified===true||active==='saved'&&saved.has(r[0]))&&matches(r,query)).map(label))].sort((a,b)=>a.localeCompare(b));
   sel.hidden=view==='globe'||!indexed;const sig=keys.join('|');if(sel.dataset.options!==sig){sel.dataset.options=sig;sel.replaceChildren(new Option('All groups',''),...keys.map(v=>new Option(v,v)))}sel.value=chosen;
 }
 function update(){
   const list=rows.filter(r=>(active==='all'||active==='motion'&&manifest[r[0]]?.verified===true||active==='hq'&&manifest[r[0]]?.hd_verified===true||active==='saved'&&saved.has(r[0]))&&(!chosen||label(r)===chosen)&&matches(r,query));
   filtered=list;if(!opening)$('#atlas-visible').textContent=list.length+' '+(list.length===1?'visual style':'visual styles');
   $('#atlas-motion-count').textContent=Object.values(manifest).filter(x=>x.verified===true).length|| (indexed?'0':'…');
   $('#atlas-saved-count').textContent=saved.size;$('#atlas-hq-count').textContent=Object.values(manifest).filter(x=>x.hd_verified===true).length;$('#atlas-clear-group').hidden=!chosen&&!query;$('#atlas-clear-group').textContent=query?'× Clear search':'← All worlds';
   $('#atlas-group').disabled=view==='globe';
   for(const key of ['all','motion','saved','hq']){const b=$('#atlas-'+key);b.classList.toggle('active',key===active);b.setAttribute('aria-pressed',String(key===active))}
   updateWorldFocus();renderSearch();invalidate();
 }
 function invalidate(){dirty=true;if(!raf&&mode==='immersive'&&!document.hidden)raf=requestAnimationFrame(frame)}
 function resize(){const rect=canvas.getBoundingClientRect();if(rect.width<1||rect.height<1)return;w=rect.width;h=rect.height;dpr=Math.max(1,Math.min(2.75,window.devicePixelRatio||1,Math.sqrt(4500000/(w*h))));canvas.width=Math.round(w*dpr);canvas.height=Math.round(h*dpr);invalidate()}
 if(typeof ResizeObserver==='function')new ResizeObserver(resize).observe(stage);else window.addEventListener('resize',resize);
 function rectPath(x,y,bw,bh,round){ctx.beginPath();if(typeof ctx.roundRect==='function'){ctx.roundRect(x,y,bw,bh,round);return}const r=Math.min(round,bw/2,bh/2);ctx.moveTo(x+r,y);ctx.arcTo(x+bw,y,x+bw,y+bh,r);ctx.arcTo(x+bw,y+bh,x,y+bh,r);ctx.arcTo(x,y+bh,x,y,r);ctx.arcTo(x,y,x+bw,y,r);ctx.closePath()}
 function thumb(row,x,y,bw,bh,alpha=1,circle=false,angle=0){
   if(x+bw/2<0||x-bw/2>w||y+bh/2<0||y-bh/2>h)return;
   ctx.save();ctx.translate(x,y);ctx.rotate(angle);ctx.globalAlpha=alpha;
   const rr=circle?bw/2:Math.min(3,bh*.13);if(circle){ctx.beginPath();ctx.arc(0,0,bw/2,0,Math.PI*2)}else rectPath(-bw/2,-bh/2,bw,bh,rr);
   ctx.clip();
   const spec=lodSpec(row[0],bw,bh,x,y,circle);if(spec){ctx.imageSmoothingEnabled=true;ctx.imageSmoothingQuality='high';if(circle){let sq=Math.min(spec.w,spec.h);ctx.drawImage(spec.img,spec.x+(spec.w-sq)/2,spec.y+(spec.h-sq)/2,sq,sq,-bw/2,-bw/2,bw,bw)}else ctx.drawImage(spec.img,spec.x,spec.y,spec.w,spec.h,-bw/2,-bh/2,bw,bh)}
   else {ctx.fillStyle='#292722';ctx.fillRect(-bw/2,-bh/2,bw,bh)}
   ctx.restore();
   if(hover?.id===row[0]){ctx.save();ctx.translate(x,y);ctx.rotate(angle);ctx.strokeStyle='#ffe1ac';ctx.lineWidth=1.6;if(circle){ctx.beginPath();ctx.arc(0,0,bw/2,0,Math.PI*2)}else rectPath(-bw/2,-bh/2,bw,bh,rr);ctx.stroke();ctx.restore()}
   hit.push({row,x,y,w:bw,h:circle?bw:bh,circle});
 }
 function globe(){
   const n=filtered.length;if(!n)return;
   const r=Math.min(w*.446,h*.446)*zoom,cx=w*.5,cy=h*.49;
   const count=n,cyaw=Math.cos(yaw),syaw=Math.sin(yaw),cp=Math.cos(pitch),sp=Math.sin(pitch);
   const points=[];
   for(let i=0;i<count;i++){
     const v=1-2*(i+.5)/count,rr=Math.sqrt(Math.max(0,1-v*v)),theta=golden*i;
     const ox=Math.cos(theta)*rr,oz=Math.sin(theta)*rr;
     const xx=ox*cyaw+oz*syaw,zz=-ox*syaw+oz*cyaw,yy=v*cp-zz*sp,z=v*sp+zz*cp;
     if(z<-.12)continue;
     const perspective=1/(1-.22*z);points.push({row:filtered[i],x:cx+xx*r*perspective,y:cy+yy*r*perspective,z,scale:perspective});
   }
   points.sort((a,b)=>a.z-b.z);
   const bw=Math.min(r*.62,Math.max(12,r*3.3/Math.sqrt(Math.max(6,count))));
   ctx.save();ctx.strokeStyle='#d6b98813';ctx.lineWidth=1;ctx.beginPath();ctx.ellipse(cx,cy,r*.99,r*.99,0,0,2*Math.PI);ctx.stroke();ctx.restore();
   for(const p of points){const dim=.19+.81*Math.max(0,p.z)**.60,scale=(.54+.46*Math.max(0,p.z))*p.scale;const ww=bw*scale;thumb(p.row,p.x,p.y,ww,ww*.58,dim,false,Math.sin(p.x*.012)*.045*(1-p.z))}
   if(count<=5){ctx.fillStyle='#e3d7bf';ctx.textAlign='center';ctx.font='12px system-ui';ctx.fillText('Select a style or change the search',cx,Math.min(h-48,cy+r+28))}
 }
 function cluster(){
   const grouped=new Map();for(const row of filtered){const key=label(row);if(!grouped.has(key))grouped.set(key,[]);grouped.get(key).push(row)}
   const worldOrder=['Cinematic','Handcrafted','Drawing & print','Light & glass','Graphic design','Naturalistic','Painterly','Scientific imaging','Puppets & models','Sculpture & relief','Surreal'];const set=[...grouped.entries()].sort((a,b)=>groupBy==='family'?worldOrder.indexOf(a[0])-worldOrder.indexOf(b[0]):a[0].localeCompare(b[0]));if(!set.length)return;
   const cols=chosen?1:w<560?2:w<1000?3:4,rowsN=Math.ceil(set.length/cols),cw=w/cols,ch=(h-75)/rowsN,circular=view==='bubbles';
   for(let j=0;j<set.length;j++){
     const [name,items]=set[j],bx=(j%cols+.5)*cw+(cols-Math.min(cols,set.length-Math.floor(j/cols)*cols))*cw/2,by=(Math.floor(j/cols)+.54)*ch+18;
     const cx=w/2+(bx-w/2)*zoom+panX,cy=h/2+(by-h/2)*zoom+panY;
     const baseRx=Math.min(cw*.46,ch*(chosen?1:.83)),baseRy=Math.min(ch*.34,baseRx*.64,Math.max(5,(ch-31)/2));
     const rx=baseRx*zoom,ry=baseRy*zoom;
     if(cx+rx<0||cx-rx>w||cy+ry+20<0||cy-ry-35>h)continue;
     const titleY=cy-ry-13;
     ctx.fillStyle='#eee6d7';ctx.font=Math.round((w<560?11:13)*Math.min(zoom,1.5))+'px system-ui';ctx.textAlign='center';ctx.fillText(name,cx,titleY,Math.max(50,cw-12));
     ctx.fillStyle='#a89a80';ctx.font='9px ui-monospace,monospace';if(ch>=53||chosen)ctx.fillText(items.length+' styles',cx,titleY+11);
     labelHit.push({name,x:cx-cw*.46*zoom,y:titleY-14,w:cw*.92*zoom,h:28});
     const n=items.length,sz=Math.min(chosen?75:42,Math.max(7,2.0*Math.sqrt(baseRx*baseRy/Math.max(1,n))))*zoom;
     for(let i=0;i<n;i++){
       const q=Math.sqrt((i+.5)/n),a=i*golden;
       const wave=running?Math.sin(t*.00065+i*.46+j)*Math.min(2.7,sz*.1):0;
       const xx=cx+Math.cos(a)*q*rx*.8+wave,yy=cy+Math.sin(a)*q*ry*.83+Math.sin(t*.00035+i)*wave*.5+6;
       const size=sz*(.76+.35*(1-q))*(.90+.17*Math.sin(i*5.21)**2);
       thumb(items[i],xx,yy,circular?size*.90:size*1.13,circular?size*.90:size*.64,.96,circular,circular?0:Math.sin(i*5.2)*.12+wave*.012);
     }
   }
 }
 function draw(){
   if(!w||!h)return;clock++;ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,w,h);hit=[];labelHit=[];
   if(!filtered.length){ctx.fillStyle='#ddd5c5';ctx.font='16px system-ui';ctx.textAlign='center';ctx.fillText(active==='saved'?'No saved styles yet':'No matching styles',w/2,h/2);return}
   if(view==='globe')globe();else cluster();pumpLOD();
 }
 function frame(now){raf=0;if(mode!=='immersive'||document.hidden||!visible||$('#detail').open)return;const dt=Math.min(100,now-(last||now));if(running&&!drag&&view==='globe'){yaw+=dt*.00009/Math.max(1,zoom*zoom);dirty=true}if(running&&view!=='globe'){t+=dt;dirty=true}
   if(dirty&&(now-last>(coarsePointer.matches?42:28)||!running)){draw();dirty=false;last=now}
   if(running||dirty)raf=requestAnimationFrame(frame)
 }
 function hitAt(x,y){for(let i=hit.length-1;i>=0;i--){const a=hit[i],dx=x-a.x,dy=y-a.y;if(a.circle?dx*dx+dy*dy<=(a.w/2)**2:Math.abs(dx)<=a.w/2+2&&Math.abs(dy)<=a.h/2+2)return a.row}return null}
 function coords(e){let r=canvas.getBoundingClientRect();return {x:e.clientX-r.left,y:e.clientY-r.top}}
 function setHover(row,x,y){const tooltip=$('#atlas-tooltip');hover=row?{id:row[0]}:null;if(row&&indexed){tooltip.replaceChildren(document.createTextNode(row[1]));let small=document.createElement('small');small.textContent=String(row[0]).padStart(3,'0')+' / '+row[2]+(manifest[row[0]]?.verified?' / Motion available':'');tooltip.append(small);tooltip.hidden=false;tooltip.style.left=Math.min(w-205,Math.max(5,x+12))+'px';tooltip.style.top=Math.max(5,Math.min(h-45,y+12))+'px';canvas.style.cursor='pointer'}else{tooltip.hidden=true;canvas.style.cursor='grab'}invalidate()}
 async function openStyle(row){if(!row||opening)return;opening=true;const panel=$('#atlas-search-panel');searchReturn=panel.hidden?null:row[0];$('#atlas-tooltip').hidden=true;if(!panel.hidden){$('#atlas-search-toggle').focus({preventScroll:true});panel.hidden=true;$('#atlas-search-toggle').setAttribute('aria-expanded','false')}else if(document.activeElement===document.body)canvas.focus({preventScroll:true});let btn=$('#atlas-shuffle');btn.setAttribute('aria-busy','true');canvas.setAttribute('aria-busy','true');$('#atlas-visible').textContent='Opening style '+row[0]+'…';try{await indexPromise;await window.AtlasDetail.open(row[0],indexed?rows:null,Object.keys(manifest).length?manifest:null);if(!$('#detail').open)throw Error('Catalog not ready')}catch(e){$('#atlas-visible').textContent='Could not open style. Try again.';console.error(e);searchReturn=null}finally{opening=false;btn.removeAttribute('aria-busy');canvas.removeAttribute('aria-busy');if($('#detail').open)$('#atlas-visible').textContent=filtered.length+' visual styles'}}
 canvas.addEventListener('pointerdown',e=>{if(e.button!==0)return;const p=coords(e);drag={...p,lastX:p.x,lastY:p.y,moved:false};canvas.setPointerCapture(e.pointerId);pointers.set(e.pointerId,p);if(pointers.size===2){const [a,b]=pointers.values();pinch={distance:Math.hypot(a.x-b.x,a.y-b.y),zoom,cx:(a.x+b.x)/2,cy:(a.y+b.y)/2};drag.moved=true}$('#atlas-tooltip').hidden=true});
 canvas.addEventListener('pointermove',e=>{const p=coords(e);if(pointers.has(e.pointerId))pointers.set(e.pointerId,p);if(pinch&&pointers.size===2){const [a,b]=pointers.values();setZoom(pinch.zoom*Math.hypot(a.x-b.x,a.y-b.y)/Math.max(1,pinch.distance),(a.x+b.x)/2,(a.y+b.y)/2);return}if(drag){let dx=p.x-drag.lastX,dy=p.y-drag.lastY;drag.lastX=p.x;drag.lastY=p.y;if(Math.hypot(p.x-drag.x,p.y-drag.y)>6)drag.moved=true;if(view==='globe'){yaw+=dx*.009/Math.max(1,zoom);pitch=Math.max(-1.5,Math.min(1.5,pitch+dy*.008/Math.max(1,zoom)));invalidate()}else{panX+=dx;panY+=dy;clampPan();invalidate()}}else if(e.pointerType==='mouse')setHover(hitAt(p.x,p.y),p.x,p.y)});
 canvas.addEventListener('pointerup',e=>{pointers.delete(e.pointerId);if(pinch){if(!pointers.size)pinch=null;drag=null;invalidate();return}if(!drag)return;const p=coords(e),moved=drag.moved;drag=null;if(!moved){const group=labelHit.find(g=>p.x>=g.x&&p.x<=g.x+g.w&&p.y>=g.y&&p.y<=g.y+g.h);if(group&&!chosen){chosen=group.name;resetZoom();update();return}const row=hitAt(p.x,p.y);if(row)openStyle(row)}invalidate()});
 canvas.addEventListener('pointercancel',e=>{pointers.delete(e.pointerId);pinch=null;drag=null;invalidate()});
 canvas.addEventListener('pointerleave',()=>{if(!drag)setHover(null,0,0)});
 canvas.addEventListener('wheel',e=>{e.preventDefault();const p=coords(e);setZoom(zoom*Math.exp(-Math.max(-200,Math.min(200,e.deltaY))*.004),p.x,p.y)},{passive:false});
 function moveView(direction){if(view==='globe'){if(direction==='left')yaw-=.18/Math.sqrt(zoom);if(direction==='right')yaw+=.18/Math.sqrt(zoom);if(direction==='up')pitch=Math.max(-1.5,pitch-.12);if(direction==='down')pitch=Math.min(1.5,pitch+.12)}else{const step=Math.min(120,Math.max(45,Math.min(w,h)*.14));if(direction==='left')panX+=step;if(direction==='right')panX-=step;if(direction==='up')panY+=step;if(direction==='down')panY-=step;clampPan()}invalidate()}
 function closeMove(){const t=$('#atlas-move-toggle');$('#atlas-move-controls').hidden=true;t.setAttribute('aria-expanded','false');t.setAttribute('aria-label','Open move view controls')}
 $('#atlas-move-toggle').onclick=()=>{const t=$('#atlas-move-toggle'),panel=$('#atlas-move-controls'),on=panel.hidden;panel.hidden=!on;t.setAttribute('aria-expanded',String(on));t.setAttribute('aria-label',on?'Close move view controls':'Open move view controls')};
 $$('[data-move]').forEach(b=>b.onclick=()=>moveView(b.dataset.move));
 canvas.addEventListener('keydown',e=>{if(['ArrowLeft','ArrowRight','ArrowUp','ArrowDown','+','=','-','Home'].includes(e.key)){e.preventDefault();if(e.key.startsWith('Arrow'))moveView(e.key.slice(5).toLowerCase());if(e.key==='+'||e.key==='=')setZoom(zoom*1.42,w/2,h/2,true);if(e.key==='-')setZoom(zoom/1.42);if(e.key==='Home')resetZoom()}});
 function clampPan(){let mx=Math.max(0,(zoom-1)*w/2),my=Math.max(0,(zoom-1)*h/2);panX=Math.max(-mx,Math.min(mx,panX));panY=Math.max(-my,Math.min(my,panY))}
 function zoomLabel(){const b=$('#atlas-zoom-reset');b.textContent=Math.round(zoom*100)+'%';b.title='Reset zoom ('+Math.round(zoom*100)+'%)';$('#atlas-zoom-in').disabled=zoom>=12;$('#atlas-zoom-out').disabled=zoom<=.7}
 function setZoom(z,ax=w/2,ay=h/2,centerTile=false){let old=zoom;zoom=Math.max(.7,Math.min(12,z));let ratio=zoom/old;if(view!=='globe'){
    if(centerTile&&zoom>old&&hit.length){let target=hit.reduce((best,v)=>Math.hypot(v.x-w/2,v.y-h/2)<Math.hypot(best.x-w/2,best.y-h/2)?v:best);panX=(panX+w/2-target.x)*ratio;panY=(panY+h/2-target.y)*ratio}
    else{panX=ax-w/2-(ax-w/2-panX)*ratio;panY=ay-h/2-(ay-h/2-panY)*ratio}clampPan()
   }lodSettled=false;clearTimeout(lodTimer);lodTimer=setTimeout(()=>{lodSettled=true;invalidate()},130);zoomLabel();invalidate()}
 function resetZoom(){zoom=1;panX=panY=0;lodSettled=true;clearTimeout(lodTimer);zoomLabel();invalidate()}
 $('#atlas-zoom-in').onclick=()=>setZoom(zoom*1.42,w/2,h/2,true);$('#atlas-zoom-out').onclick=()=>setZoom(zoom/1.42);$('#atlas-zoom-reset').onclick=resetZoom;
 $('#atlas-clear-group').onclick=()=>{chosen='';query='';$('#atlas-search').value='';resetZoom();update()};
 function togglePause(){running=!running;const b=$('#atlas-pause');b.setAttribute('aria-pressed',String(!running));b.setAttribute('aria-label',running?'Pause animation':'Resume animation');b.querySelector('svg').innerHTML=running?'<path d="M9 5v14M15 5v14"/>':'<path d="m8 5 11 7-11 7z"/>';invalidate()}
 if(!running){running=true;togglePause()}$('#atlas-pause').onclick=togglePause;
 prefers.addEventListener?.('change',e=>{if(e.matches&&running||!e.matches&&!running)togglePause()});
 function setMode(next,focus=true){mode=next;document.body.classList.remove('mode-immersive','mode-grid','mode-studio');document.body.classList.add('mode-'+next);if(next==='immersive'){window.stopStudioMotion?.();window.scrollTo(0,0);resize();invalidate();if(focus)$('#atlas-title').focus({preventScroll:true})}else{if(raf)cancelAnimationFrame(raf);raf=0;window.scrollTo(0,0);if(next==='studio'){window.AtlasDetail.studio(indexed?rows:null,Object.keys(manifest).length?manifest:null).catch(()=>{});window.startStudioMotion?.();if(focus)$('#hero-title').focus({preventScroll:true})}else{window.stopStudioMotion?.();window.AtlasDetail.grid(query,active,'',indexed?rows:null,Object.keys(manifest).length?manifest:null).catch(()=>{});if(focus)$('#library-title').focus({preventScroll:true})}}}
 function setView(v){if(v==='grid'){history.replaceState(null,'','#explore');setMode('grid');return}view=v;chosen='';closeMove();resetZoom();$('#immersive').dataset.view=v;$('.atlas-intro p').textContent=v==='globe'?'Drag to rotate, or use Move controls. Zoom up to 12×.':'Pinch to zoom, drag to pan, or choose a group. Move controls also work.';for(const b of $$('button[data-view]')){let on=b.dataset.view===v;b.classList.toggle('active',on);b.setAttribute('aria-pressed',String(on))}$('#atlas-view-label').textContent=String(names.indexOf(v)+1).padStart(2,'0')+' / '+v.toUpperCase();$('#atlas-canvas').setAttribute('aria-label','Interactive '+v+' style atlas. Select a style or use search.');update()}
 for(const b of $$('button[data-view]'))b.onclick=()=>setView(b.dataset.view);
 $('#atlas-world-focus').onchange=e=>{chosen=e.target.value;resetZoom();update()};
 $('#atlas-group').onchange=e=>{groupBy=e.target.value;chosen='';if(view==='globe')setView('bubbles');update()};
 for(const key of ['all','motion','saved','hq'])$('#atlas-'+key).onclick=()=>{active=key;chosen='';resetZoom();update()};
 $('#atlas-studio').onclick=()=>{history.replaceState(null,'','#studio');setMode('studio')};
 $('#back-atlas').onclick=()=>{history.replaceState(null,'',location.pathname+location.search);setMode('immersive')};
 $('#atlas-shuffle').onclick=()=>{if(filtered.length)openStyle(filtered[Math.floor(Math.random()*filtered.length)])};
 function renderSearch(){
   const box=$('#atlas-search-results');if($('#atlas-search-panel').hidden)return;box.replaceChildren();
   if(!indexed){let p=document.createElement('div');p.className='search-message';p.textContent=indexFailed?'Search index unavailable. Retry below.':'Loading searchable style names…';box.append(p);if(indexFailed){let b=document.createElement('button');b.className='atlas-result';b.textContent='Retry search';b.onclick=loadIndex;box.append(b)}return}
   const results=filtered.slice(0,36);let p=document.createElement('div');p.className='search-message';p.textContent=filtered.length+' matching styles'+(filtered.length>36?' · first 36 shown':'');box.append(p);const live=$('#atlas-search-live');if(live.textContent!==p.textContent)live.textContent=p.textContent;if(!filtered.length){let clear=document.createElement('button');clear.className='atlas-search-grid';clear.textContent='Clear search';clear.onclick=()=>{$('#atlas-search').value='';query='';chosen='';update();$('#atlas-search').focus()};box.append(clear)}else if(filtered.length>36){const all=document.createElement('button');all.className='atlas-search-grid';all.textContent='Browse all '+filtered.length+' results in Grid';all.onclick=()=>{history.replaceState(null,'','#explore');setMode('grid')};box.append(all)}
   for(const row of results){const b=document.createElement('button');b.className='atlas-result';b.type='button';b.dataset.resultId=row[0];const img=document.createElement('span');img.className='atlas-result-thumb';img.style.backgroundPosition=(-((row[0]-1)%21)*70)+'px '+(-Math.floor((row[0]-1)/21)*39)+'px';const tx=document.createElement('span');tx.className='atlas-result-text';const strong=document.createElement('strong');strong.textContent=row[1];const small=document.createElement('small');small.textContent=row[2]+' · '+row[5]+(manifest[row[0]]?.verified?' · Motion':'');tx.append(strong,small);const num=document.createElement('span');num.className='atlas-result-number';num.textContent=String(row[0]).padStart(3,'0')+' ↗';b.append(img,tx,num);b.onclick=()=>openStyle(row);box.append(b)}
 }
 function openSearch(){ closeMove();$('#atlas-search-panel').hidden=false;$('#atlas-search-toggle').setAttribute('aria-expanded','true');renderSearch();$('#atlas-search').focus()}
 function closeSearch(){ $('#atlas-search-panel').hidden=true;$('#atlas-search-toggle').setAttribute('aria-expanded','false');query='';$('#atlas-search').value='';update();$('#atlas-search-toggle').focus()}
 $('#atlas-search-toggle').onclick=()=>$('#atlas-search-panel').hidden?openSearch():closeSearch();
 $('#atlas-search-close').onclick=closeSearch;$('#atlas-search').oninput=e=>{query=e.target.value;chosen='';update()};
 $('#atlas-search').onkeydown=e=>{if(e.key==='Enter'&&filtered.length){e.preventDefault();openStyle(filtered[0])}if(e.key==='ArrowDown'){e.preventDefault();$('#atlas-search-results .atlas-result')?.focus()}if(e.key==='Escape'){e.preventDefault();closeSearch()}};
 $('#atlas-search-results').addEventListener('keydown',e=>{if(e.key==='ArrowDown'||e.key==='ArrowUp'){const results=$$('#atlas-search-results .atlas-result'),i=results.indexOf(document.activeElement);if(i>=0){e.preventDefault();let next=results[i+(e.key==='ArrowDown'?1:-1)];if(next)next.focus();else if(e.key==='ArrowUp')$('#atlas-search').focus()}}});
 document.addEventListener('keydown',e=>{if(mode!=='immersive'||$('#detail').open)return;const panel=$('#atlas-search-panel');if(e.key==='Escape'){if(!panel.hidden){e.preventDefault();closeSearch()}else if(!$('#atlas-move-controls').hidden){e.preventDefault();closeMove();$('#atlas-move-toggle').focus()}else $('#atlas-tooltip').hidden=true;return}if((e.key.toLowerCase()==='k'&&(e.ctrlKey||e.metaKey))||(e.key==='/'&&document.activeElement===canvas)){e.preventDefault();openSearch()}});
 $('#skip-content').addEventListener('click',e=>{e.preventDefault();const target=mode==='immersive'?'#atlas-title':mode==='studio'?'#hero-title':'#library-title';$(target).focus();$(target).scrollIntoView({block:'start'})});
 window.addEventListener('atlas:saved',e=>{saved=new Set(e.detail);update()});
 document.addEventListener('visibilitychange',()=>{if(!document.hidden)invalidate()});
 $('#detail').addEventListener('close',()=>{if(mode==='immersive'){invalidate();if(searchReturn!==null){const id=searchReturn;searchReturn=null;openSearch();$('#atlas-search-results [data-result-id="'+id+'"]')?.focus({preventScroll:true})}}});
 atlas.onload=()=>{loaded=true;$('#atlas-loader').hidden=true;invalidate()};if(atlas.complete&&atlas.naturalWidth){loaded=true;$('#atlas-loader').hidden=true}
 atlas.onerror=()=>{const loader=$('#atlas-loader');loader.hidden=false;const msg=loader.querySelector('span:nth-child(2)');if(msg)msg.textContent='Visual thumbnails unavailable.';};
 function loadIndex(){indexFailed=false;renderSearch();indexPromise=fetch('gallery/quick-index.json',{priority:'low'}).then(r=>{if(!r.ok)throw Error('Index unavailable');return r.json()}).then(data=>{if(data.length!==630)throw Error('Invalid index');rows=data;indexed=true;update()}).catch(e=>{indexFailed=true;renderSearch();console.error(e)});return indexPromise}
 loadIndex();
 fetch('animated-previews/manifest.json',{cache:'no-cache',priority:'low'}).then(r=>r.ok?r.json():null).then(data=>{if(data?.previews){manifest=data.previews;update()}}).catch(()=>{});
 function handleLocation(){const hash=location.hash.match(/^#style-(\d+)$/);if(hash&&Number(hash[1])>=1&&Number(hash[1])<=630){openStyle([Number(hash[1])])}else if(location.hash==='#explore'&&mode!=='studio')setMode('grid');else if(location.hash==='#studio')setMode('studio');else if(!location.hash&&mode!=='immersive')setMode('immersive')}
 window.addEventListener('hashchange',handleLocation);handleLocation();
 update();resize();
})();
