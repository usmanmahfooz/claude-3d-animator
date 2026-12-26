(() => {
  'use strict';
  const $=s=>document.querySelector(s), $$=s=>Array.from(document.querySelectorAll(s));
  const els={grid:$('#grid'),search:$('#search'),family:$('#family'),sort:$('#sort'),advanced:$('#advanced'),modal:$('#detail'),status:$('#result-count'),shown:$('#shown'),more:$('#load-more')};
  const sourceRepo='https://github.com/usmanmahfooz/claude-3d-animator';
  let initialized=null, reelBuilt=false;const recipeChunks=new Map();
  const state={catalog:[],byId:new Map(),manifest:{previews:{}},status:'all',shown:24,results:[],current:null,playing:false,animateCards:false,saved:new Set(),facets:{},lastFocus:null};
  const featured=[503,630,535,285,370,489,527,98,341,426,586,555];
  const facetKeys=[['collection','Collection'],['mood','Mood'],['camera','Camera'],['movement','Motion'],['light','Lighting'],['scale','Scale']];
  const placeholder=(tag,cls,text)=>{const e=document.createElement(tag);if(cls)e.className=cls;if(text!==undefined)e.textContent=text;return e};
  const normalize=s=>String(s??'').normalize('NFKD').replace(/\p{Diacritic}/gu,'').toLowerCase().replace(/[^\p{L}\p{N}]+/gu,' ').trim();
  const pad=n=>String(n).padStart(3,'0');
  const bookmarkSvg='<svg aria-hidden="true" viewBox="0 0 24 24"><path d="M6 3.5h12v17l-6-4.1-6 4.1z" stroke-linejoin="round"/></svg>';
  try{const v=JSON.parse(localStorage.getItem('animator-atlas-saved-v1')||'[]');state.saved=new Set(v.filter(Number.isInteger));}catch{}
  function setToast(msg){const t=$('#toast');t.textContent=msg;t.hidden=false;clearTimeout(setToast.timer);setToast.timer=setTimeout(()=>{t.hidden=true},2300)}
  async function copyText(text,label){try{await navigator.clipboard.writeText(text)}catch{const el=placeholder('textarea');el.value=text;el.setAttribute('readonly','');el.style.position='fixed';el.style.opacity='0';(els.modal.open?els.modal:document.body).append(el);el.select();const done=document.execCommand('copy');el.remove();if(!done){setToast('Copy is unavailable in this browser.');return}}setToast(label)}
  function mediaPath(asset){if(typeof asset!=='string'||!/^docs\/(?:atlas|animated-previews)\/[a-zA-Z0-9_./-]+\.(?:gif|webp|png|jpg)$/i.test(asset)||asset.includes('..'))return null;return asset.slice(5)}
  function animated(style){const entry=state.manifest.previews?.[style.number];return entry?.verified===true&&mediaPath(entry.asset)?entry:null}
  const sourceStill='https://raw.githubusercontent.com/petergpt/cpp-3d-styles/21d98c164488e72c8a36d21b4824247d39ea9118/skills/code-to-video-cpp/library/stills/';
  function hdPath(style){const e=animated(style),a=e?.hd_asset;return e?.hd_verified===true&&typeof a==='string'&&/^docs\/animated-previews\/hd\/[a-zA-Z0-9_-]+\.mp4$/.test(a)?a.slice(5):null}
  function hdLabel(s){const e=animated(s);return e?.hd_width&&e?.hd_height?e.hd_width+'×'+e.hd_height:'High resolution'}
  function highStillSpec(n){return {url:sourceStill+n+'.webp',sheetW:544,sheetH:306,x:0,y:0,w:544,h:306,fallback:stillSpec(n)}}
  function stillSpec(n){const base=Math.floor((n-1)/90)*90+1,idx=(n-1)%90;return {url:'gallery/thumbs/'+pad(base)+'-'+pad(base+89)+'.webp',sheetW:1152,sheetH:1620,x:(idx%6)*192,y:Math.floor(idx/6)*108,w:192,h:108}}
  function quickSpec(n){return {url:'gallery/quick-atlas.webp',sheetW:1008,sheetH:810,x:(n-1)%21*48,y:Math.floor((n-1)/21)*27,w:48,h:27}}
  function animationSpec(style){const e=animated(style);if(!e)return null;const url=mediaPath(e.asset);
    if(e.layout==='individual'||e.hero)return {url,sheetW:384,sheetH:216,x:0,y:0,w:384,h:216};
    if(e.layout==='2x2'&&e.tile>=1&&e.tile<=4){let i=e.tile-1;return {url,sheetW:416,sheetH:348,x:11+(i%2)*202,y:35+Math.floor(i/2)*153,w:192,h:108}}
    return null;
  }
  const obs='IntersectionObserver' in window ? new IntersectionObserver(entries=>{for(const e of entries){if(e.isIntersecting){const box=e.target;obs.unobserve(box);const img=box.querySelector('img[data-src]');if(img){img.src=img.dataset.src;delete img.dataset.src}}}},{rootMargin:'180px'}) : null;
  function sprite(spec,alt,lazy=true,number=null){const box=placeholder('div','sprite');box.style.aspectRatio=spec.w+'/'+spec.h;if(number){box.style.backgroundImage='url(gallery/quick-atlas.webp)';box.style.backgroundSize='2100% 3000%';box.style.backgroundPosition=((number-1)%21/20*100)+'% '+(Math.floor((number-1)/21)/29*100)+'%';box.style.backgroundRepeat='no-repeat'}const img=placeholder('img','lazy-img');img.alt=alt;img.decoding='async';img.style.width=(spec.sheetW/spec.w*100)+'%';img.style.left=(-spec.x/spec.w*100)+'%';img.style.top=(-spec.y/spec.h*100)+'%';img.addEventListener('load',()=>img.classList.add('ready'),{once:true});img.addEventListener('error',()=>{if(spec.fallback){const f=spec.fallback;img.style.width=(f.sheetW/f.w*100)+'%';img.style.left=(-f.x/f.w*100)+'%';img.style.top=(-f.y/f.h*100)+'%';img.src=f.url}else{img.alt='Preview unavailable';img.classList.remove('ready')}},{once:true});box.append(img);if(lazy&&obs){img.dataset.src=spec.url;obs.observe(box)}else img.src=spec.url;return box}
  function hdVideo(s,lazy=false,controls=false,onFail=null){
    const box=sprite(lazy?stillSpec(s.number):highStillSpec(s.number),s.style+' reference',lazy,s.number);
    const vid=placeholder('video','hd-preview');vid.muted=true;vid.loop=true;vid.playsInline=true;vid.preload='none';vid.autoplay=true;vid.controls=controls;vid.setAttribute('aria-label',s.style+' high-resolution C++ animation');box.append(vid);
    let failed=false;const begin=()=>{if(failed)return;if(!vid.src){vid.src=hdPath(s);vid.preload='metadata'}vid.play().catch(()=>{})};
    vid.addEventListener('loadeddata',()=>{vid.classList.add('ready')});
    vid.addEventListener('error',()=>{failed=true;vid.remove();if(onFail)onFail();else if(animationSpec(s))box.replaceWith(sprite(animationSpec(s),s.style+' standard motion',lazy,s.number))},{once:true});
    if(lazy&&'IntersectionObserver'in window){const watcher=new IntersectionObserver(entries=>{if(!box.isConnected){watcher.disconnect();return}if(entries[0].isIntersecting)begin();else vid.pause()},{rootMargin:'30px'});watcher.observe(box)}else begin();
    return box;
  }
  function buildReel(){
    if(reelBuilt)return;reelBuilt=true;
    const reel=$('#reel'); if(!reel)return;
    const reduced=window.matchMedia('(prefers-reduced-motion: reduce)');
    for(const [id,genre] of [[503,'CINEMATIC WORLDS'],[630,'MOTION DESIGN'],[535,'ILLUSTRATED WORLDS']]){
      const style=state.byId.get(id);if(!style)continue;
      const link=placeholder('a','reel-card');link.href='#style-'+id;
      const media=placeholder('div','reel-media');
      let playing=false;
      function update(on){if(playing===on&&media.childElementCount)return;playing=on;media.replaceChildren(on&&hdPath(style)?hdVideo(style):sprite(on&&animationSpec(style)?animationSpec(style):stillSpec(id),style.style+(on?' motion study':' reference still'),false,id))}
      update(false);
      const caption=placeholder('div','reel-caption'),label=placeholder('div','reel-label');
      label.append(placeholder('span','reel-genre',genre),placeholder('strong','',style.style));
      caption.append(label,placeholder('span','reel-id',pad(id)+' ↗'));
      const badge=placeholder('span','reel-badge',animated(style)?'MOTION':'STILL');media.append(badge); // restored by update
      function display(on){update(on);if(!media.contains(badge))media.append(badge)}
      if('IntersectionObserver'in window){const observer=new IntersectionObserver(entries=>display(entries[0].isIntersecting&&!reduced.matches),{threshold:.15});observer.observe(link);reduced.addEventListener?.('change',e=>{if(e.matches)display(false)})}else display(!reduced.matches);
      link.append(media,caption);link.addEventListener('click',e=>{e.preventDefault();openDetail(style,!!animated(style))});reel.append(link);
    }
  }
  function bookmarkButton(s){const b=placeholder('button','bookmark');b.type='button';b.innerHTML=bookmarkSvg;b.title=state.saved.has(s.number)?'Remove saved style':'Save style';b.setAttribute('aria-label',b.title+' '+s.style);b.setAttribute('aria-pressed',String(state.saved.has(s.number)));b.dataset.save=String(s.number);b.addEventListener('click',()=>toggleSave(s.number));return b}
  function updateSaved(){ window.dispatchEvent(new CustomEvent('atlas:saved',{detail:[...state.saved]})); $('#saved-count').textContent=state.saved.size; $$('[data-save]').forEach(b=>{const n=Number(b.dataset.save);b.setAttribute('aria-pressed',String(state.saved.has(n)));b.title=state.saved.has(n)?'Remove saved style':'Save style'});if(state.current){const b=$('#detail-save');const saved=state.saved.has(state.current.number);b.textContent=saved?'Remove saved style':'Save style';b.setAttribute('aria-pressed',String(saved))}}
  function toggleSave(n){if(state.saved.has(n)){state.saved.delete(n);setToast('Removed from saved styles')}else{state.saved.add(n);setToast('Saved to your library')}try{localStorage.setItem('animator-atlas-saved-v1',JSON.stringify([...state.saved]))}catch{}updateSaved();if(state.status==='saved')applyFilters(false)}
  function card(s){const art=placeholder('article','card');art.dataset.style=String(s.number);
    const b=placeholder('button','card-media');b.type='button';b.setAttribute('aria-label','Open '+s.style+' style '+s.number);const media=state.animateCards&&animationSpec(s)?animationSpec(s):stillSpec(s.number);b.append(state.animateCards&&hdPath(s)?hdVideo(s,true):sprite(media,s.style+(state.animateCards&&animated(s)?' animated preview':' reference still'),true,s.number));
    const tag=placeholder('span','preview-state'+(animated(s)?' motion':''));if(animated(s)){tag.append(placeholder('i'));tag.append(document.createTextNode(hdPath(s)?' High-res':' Animated'))}else tag.textContent='Still';b.append(tag);
    const overlay=placeholder('div','play-overlay');const play=placeholder('span','',animated(s)?'▶':'↗');overlay.setAttribute('aria-hidden','true');overlay.append(play);b.append(overlay);b.addEventListener('click',()=>openDetail(s,!!animated(s)));
    const foot=placeholder('div','card-bottom'), open=placeholder('button','card-open');open.type='button';open.append(placeholder('span','card-code',pad(s.number)+' / '+s.id.toUpperCase()),placeholder('span','card-title',s.style),placeholder('span','card-family',s.recipe.family+' · '+s.recipe.mood));open.addEventListener('click',()=>openDetail(s,!!animated(s)));foot.append(open,bookmarkButton(s));art.append(b,foot);return art}
  function score(s,q){if(!q)return 0;const norm=normalize(q);if(!norm)return 0;const n=norm.replace(/^style /,'');if(/^\d+$/.test(n))return Number(n)===s.number?10000:(s.number.toString().startsWith(n)?50:-1);if(n===normalize(s.id))return 10000;
    const terms=n.split(' ').filter(w=>w.length), name=s._name, primary=s._primary, body=s._search;
    let points=0;for(const t of terms){if(name.includes(t))points+=14;else if(primary.includes(t))points+=8;else if(body.includes(t))points+=3;else return -1}if(name===n)points+=70;else if(name.includes(n))points+=35;if(primary.includes(n))points+=14;return points;
  }
  function feat(s){let i=featured.indexOf(s.number);return i>=0?i:9999}
  function applyFilters(resetShown=true){if(resetShown)state.shown=24;const q=els.search.value.trim(),cat=els.family.value,sort=els.sort.value;let matched=[];
    for(const s of state.catalog){if(cat&&s.recipe.family!==cat)continue;if(state.status==='animated'&&!animated(s))continue;if(state.status==='hq'&&!hdPath(s))continue;if(state.status==='stills'&&animated(s))continue;if(state.status==='saved'&&!state.saved.has(s.number))continue;let ok=true;for(const [key,value] of Object.entries(state.facets)){if(value&&(key==='collection'?s.collection:s.recipe[key])!==value){ok=false;break}}if(!ok)continue;const points=score(s,q);if(points<0)continue;matched.push({s,points})}
    matched.sort((a,b)=>{if(q&&a.points!==b.points)return b.points-a.points;let A=a.s,B=b.s;if(sort==='id')return A.number-B.number;if(sort==='az')return A.style.localeCompare(B.style);if(sort==='recent'){let aDate=animated(A)?.published_on||'',bDate=animated(B)?.published_on||'';return bDate.localeCompare(aDate)||Number(!!animated(B))-Number(!!animated(A))||A.number-B.number}return Number(!!animated(B))-Number(!!animated(A))||feat(A)-feat(B)||A.number-B.number});
    state.results=matched.map(x=>x.s);renderGrid();
  }
  function renderGrid(){if(obs)obs.disconnect();els.grid.replaceChildren(...state.results.slice(0,state.shown).map(card));els.grid.setAttribute('aria-busy','false');const n=state.results.length;els.status.textContent=n.toLocaleString()+' matching '+(n===1?'style':'styles');$('#empty').hidden=n!==0;els.more.hidden=n<=state.shown;els.shown.textContent=n?'Showing '+Math.min(state.shown,n)+' of '+n+' styles':'';updateSaved()}
  function setStatus(s){state.status=s;$$('[data-status]').forEach(b=>{let active=b.dataset.status===s;b.classList.toggle('active',active);b.setAttribute('aria-pressed',String(active))});applyFilters()}
  function fillOptions(select,values){for(const value of [...new Set(values.filter(Boolean))].sort((a,b)=>a.localeCompare(b))){const option=placeholder('option','',value);option.value=value;select.append(option)}}
  function setupFacets(){fillOptions(els.family,state.catalog.map(s=>s.recipe.family));for(const [key,label] of facetKeys){const l=placeholder('label','',label), sel=placeholder('select');sel.dataset.facet=key;sel.setAttribute('aria-label',label);const option=placeholder('option','','All '+label.toLowerCase());option.value='';sel.append(option);fillOptions(sel,state.catalog.map(s=>key==='collection'?s.collection:s.recipe[key]));sel.addEventListener('change',()=>{state.facets[key]=sel.value;applyFilters()});l.append(sel);els.advanced.append(l)}}
  function resetFilters(){els.search.value='';els.family.value='';els.sort.value='featured';state.facets={};$$('[data-facet]').forEach(s=>s.value='');$('#clear-search').hidden=true;setStatus('all')}
  function renderDetailMedia(){
    const s=state.current,anim=animationSpec(s),hd=hdPath(s),use=state.playing&&anim,media=$('#detail-media'),note=$('#detail-note'),b=$('#toggle-play');
    if(use&&hd){
      media.replaceChildren(hdVideo(s,false,true,()=>{if(state.current===s&&state.playing){media.replaceChildren(sprite(anim,s.style+' standard preview',false,s.number));note.textContent='High-resolution video unavailable. Playing the standard C++ preview.'}}));
      note.textContent='High-resolution C++ render · '+hdLabel(s)+' · use video controls for fullscreen.';
    }else{
      media.replaceChildren(sprite(use?anim:highStillSpec(s.number),s.style+(use?' animated preview':' high-resolution reference still'),false,s.number));
      note.textContent=anim?(use?'Playing the standard C++ preview. A higher-resolution render is queued.':hd?'High-resolution motion available · '+hdLabel(s)+'. Select Play to watch.':'Motion available. High-resolution version being rendered.'):'High-resolution reference still and complete recipe. Motion preview pending.';
    }
    b.disabled=!anim;b.textContent=anim?(use?'Pause preview':hd?'Play high-res':'Play preview'):'Preview pending';
  }
  function fullRecipe(s){let r=s.recipe;let lines=['STYLE '+pad(s.number)+' / '+s.style,'Study: '+s.title,'Family: '+r.family,'Mood: '+r.mood,'Camera: '+r.camera,'Motion: '+r.movement,'Lighting: '+r.light,'',s.description];for(const [key,label] of [['signature','LOOK'],['form','FORM'],['surface','SURFACE'],['optics','LIGHT & OPTICS'],['timing','MOTION & TIMING'],['check','REVIEW'],['source','C++ SOURCE']])if(r[key])lines.push('',label+': '+r[key]);lines.push('','Source project: '+sourceRepo,'MIT library notice: '+sourceRepo+'/blob/main/3d-animator/styles-catalog/LICENSE');return lines.join('\n')}
  async function openDetail(s,play){if(!s)return;if(!s._full){try{await hydrate(s)}catch(e){setToast('Could not load recipe. Please try again.');return}}if(!els.modal.open)state.lastFocus=document.activeElement;state.current=s;state.playing=!!play&&!!animationSpec(s)&&!window.matchMedia('(prefers-reduced-motion: reduce)').matches;$('#detail-kicker').textContent='STYLE '+pad(s.number)+' / '+s.id.toUpperCase()+' / '+s.recipe.family.toUpperCase();$('#detail-title').textContent=s.style;$('#detail-description').textContent=s.description||s.title;$('#detail-tags').replaceChildren(...[s.recipe.family,s.recipe.mood,s.recipe.camera,s.recipe.movement,s.recipe.light].filter(Boolean).map(x=>placeholder('span','tag',x)));
    const fields=[];for(const [key,label] of [['signature','Signature look'],['form','Form & geometry'],['surface','Surface & materials'],['optics','Lighting & optics'],['timing','Motion & timing'],['check','What to check'],['source','C++ entry']])if(s.recipe[key]){const f=placeholder('div','recipe-field');f.append(placeholder('b','',label),placeholder('div','',s.recipe[key]));fields.push(f)}$('#recipe-fields').replaceChildren(...fields);
    const command='python3 scripts/style_catalog.py extract '+s.number+' ./study-'+s.number;$('#extract-command').textContent=command;
    $('#palette').replaceChildren(...s.palette.filter(c=>/^#[0-9a-f]{6}$/i.test(c)).map(c=>{const b=placeholder('span');b.style.background=c;b.title=c;return b}));
    renderDetailMedia();updateSaved();const choices=state.results.length?state.results:state.catalog;const index=choices.indexOf(s);$('#detail-position').textContent=index>=0?(index+1)+' / '+choices.length:'Style '+pad(s.number);$('#previous').disabled=index<=0;$('#next').disabled=index<0||index>=choices.length-1;if(!els.modal.open)els.modal.showModal();els.modal.scrollTop=0;
    history.replaceState(null,'','#style-'+s.number);$('#close-detail').focus({preventScroll:true});
  }
  function move(n){if(!state.current)return;const list=state.results.length?state.results:state.catalog;const i=list.indexOf(state.current);if(list[i+n])openDetail(list[i+n],!!animated(list[i+n]))}
  $('#close-detail').addEventListener('click',()=>els.modal.close());els.modal.addEventListener('click',e=>{if(e.target===els.modal){const b=els.modal.getBoundingClientRect();if(e.clientX<b.left||e.clientX>b.right||e.clientY<b.top||e.clientY>b.bottom)els.modal.close()}});
  els.modal.addEventListener('close',()=>{state.current=null;state.playing=false;$('#detail-media').replaceChildren();history.replaceState(null,'',document.body.classList.contains('mode-immersive')?location.pathname+location.search:'#explore');state.lastFocus?.focus?.({preventScroll:true})});
  $('#toggle-play').addEventListener('click',()=>{state.playing=!state.playing;renderDetailMedia()});$('#detail-save').addEventListener('click',()=>{if(state.current)toggleSave(state.current.number)});$('#copy-recipe').addEventListener('click',()=>{if(state.current)copyText(fullRecipe(state.current),'Recipe copied')});$('#copy-command').addEventListener('click',()=>copyText($('#extract-command').textContent,'Command copied'));$('#previous').addEventListener('click',()=>move(-1));$('#next').addEventListener('click',()=>move(1));
  els.search.addEventListener('input',()=>{ $('#clear-search').hidden=!els.search.value;applyFilters() });$('#clear-search').addEventListener('click',()=>{els.search.value='';$('#clear-search').hidden=true;els.search.focus();applyFilters()});els.family.addEventListener('change',()=>applyFilters());els.sort.addEventListener('change',()=>applyFilters());$$('[data-status]').forEach(b=>b.addEventListener('click',()=>setStatus(b.dataset.status)));$('#nav-saved').addEventListener('click',()=>{setStatus('saved');$('#explore').scrollIntoView()});$('#filter-toggle').addEventListener('click',()=>{const b=$('#filter-toggle');const opening=els.advanced.hidden;els.advanced.hidden=!opening;b.setAttribute('aria-expanded',String(opening));b.lastElementChild.textContent=opening?'−':'+'});$('#reset').addEventListener('click',resetFilters);$('#empty-reset').addEventListener('click',resetFilters);
  $('#animate-cards').addEventListener('click',()=>{state.animateCards=!state.animateCards;const b=$('#animate-cards');b.setAttribute('aria-pressed',String(state.animateCards));b.textContent=state.animateCards?'Pause cards':'Animate cards';renderGrid()});
  els.more.addEventListener('click',()=>{const previous=state.shown;state.shown+=24;const fragment=document.createDocumentFragment();for(const s of state.results.slice(previous,state.shown))fragment.append(card(s));els.grid.append(fragment);els.more.hidden=state.results.length<=state.shown;els.shown.textContent='Showing '+Math.min(state.shown,state.results.length)+' of '+state.results.length+' styles'});$('#surprise').addEventListener('click',()=>{const list=state.results.length?state.results:state.catalog;if(list.length){const s=list[Math.floor(Math.random()*list.length)];openDetail(s,!!animated(s))}});
  document.addEventListener('keydown',e=>{if(e.key==='/'&&!document.body.classList.contains('mode-immersive')&&!els.modal.open&&!['INPUT','TEXTAREA','SELECT'].includes(document.activeElement.tagName)){e.preventDefault();els.search.focus()}if(els.modal.open&&e.key==='ArrowRight'){e.preventDefault();move(1)}if(els.modal.open&&e.key==='ArrowLeft'){e.preventDefault();move(-1)}});
  function compact(row){const [number,style,family,id,title,mood,camera,movement,light,scale,collection,tags,description]=row;const s={number,style,id,title,collection,description,recipe:{family,mood,camera,movement,light,scale,tags:tags.split(' ')},palette:[],_full:false};s._name=normalize(style+' '+title);s._primary=normalize(row.slice(1,12).join(' '));s._search=normalize(description);return s}
  async function hydrate(s){if(s._full)return s;let start=Math.floor((s.number-1)/30)*30+1;if(!recipeChunks.has(start)){let promise=fetch('gallery/recipes/'+pad(start)+'.json').then(r=>{if(!r.ok)throw Error('Recipe unavailable');return r.json()}).then(entries=>{for(const full of entries){let current=state.byId.get(full.number);if(current){Object.assign(current,full,{_full:true});current._search=normalize([full.description,...Object.values(full.recipe).filter(v=>typeof v==='string')].join(' '))}}return entries}).catch(err=>{recipeChunks.delete(start);throw err});recipeChunks.set(start,promise)}await recipeChunks.get(start);return s}
  async function init(seed,seedManifest){try{const [rows,m]=await Promise.all([seed?.length===630?Promise.resolve(seed):fetch('gallery/quick-index.json').then(r=>{if(!r.ok)throw Error('Catalog not available');return r.json()}),seedManifest?Promise.resolve({previews:seedManifest}):fetch('animated-previews/manifest.json',{cache:'no-cache'}).then(r=>r.ok?r.json():{previews:{}})]);if(!Array.isArray(rows)||rows.length!==630)throw Error('Unexpected catalog size');state.manifest=m;state.catalog=rows.map(compact);for(const s of state.catalog)state.byId.set(s.number,s);const count=state.catalog.filter(animated).length;$('#total-stat').textContent=state.catalog.length;$('#all-badge').textContent=state.catalog.length;$('#motion-stat').textContent=count;$('#animated-badge').textContent=count;$('#hq-badge').textContent=state.catalog.filter(hdPath).length;$('#coverage-label').textContent=count+' / '+state.catalog.length+' · '+(count/state.catalog.length*100).toFixed(1)+'%';$('#coverage-track').setAttribute('aria-valuenow',count);requestAnimationFrame(()=>{$('#coverage-fill').style.width=(count/state.catalog.length*100)+'%'});setupFacets();updateSaved();applyFilters();
    }catch(err){els.status.textContent='The catalog could not load. Please refresh.';els.grid.setAttribute('aria-busy','false');let a=placeholder('a','secondary','Open the GitHub style catalog');a.href=sourceRepo+'/blob/main/3d-animator/styles-catalog/CATALOG.md';els.grid.replaceChildren(a);console.error(err);throw err}}
  $('#all-motion').addEventListener('click',()=>{setStatus('animated')});
  function ensure(seed,m){if(!initialized)initialized=init(seed,m).catch(e=>{initialized=null;throw e});return initialized}
  window.AtlasDetail={
    async open(id,seed,m){await ensure(seed,m);const s=state.byId.get(Number(id));if(s)await openDetail(s,false)},
    async grid(query='',status='all',family='',seed,m){await ensure(seed,m);els.search.value=query;$('#clear-search').hidden=!query;els.family.value=family;setStatus(status==='motion'?'animated':status)},
    async studio(seed,m){await ensure(seed,m);buildReel()}
  };
})();
