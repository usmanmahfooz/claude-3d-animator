/* Controls the silent, original C++ motion study. Respect accessibility and
   suspend decoding when the artwork is out of view. */
(() => {
  'use strict';
  const video=document.getElementById('motion-video'), button=document.getElementById('motion-pause');
  if(!video||!button)return;
  const preference=matchMedia('(prefers-reduced-motion: reduce)');
  let userPaused=preference.matches, visible=true;
  function update(){
    const paused=userPaused||video.paused;
    button.textContent=paused?'Play sculpture':'Pause sculpture';
    button.setAttribute('aria-pressed',String(paused));
    button.setAttribute('aria-label',paused?'Play sculpture animation':'Pause sculpture animation');
  }
  function sync(){
    if(!video.getAttribute("src")||userPaused||!visible||document.hidden){video.pause();update();return}
    video.play().then(update).catch(()=>{userPaused=true;update()});
  }
  if(userPaused)video.removeAttribute('autoplay');
  button.addEventListener('click',()=>{userPaused=!video.paused;sync()});
  video.addEventListener('play',update);video.addEventListener('pause',update);
  video.addEventListener('error',()=>{button.disabled=true;button.textContent='Sculpture still'});
  document.addEventListener('visibilitychange',sync);
  if('IntersectionObserver'in window)new IntersectionObserver(entries=>{visible=entries[0].isIntersecting;sync()},{rootMargin:'30px'}).observe(video);
  preference.addEventListener?.('change',e=>{userPaused=e.matches;sync()});
  window.startStudioMotion=()=>{if(!video.getAttribute("src")){video.poster=video.dataset.poster;video.src=video.dataset.src;video.preload="metadata";}sync()};
  window.stopStudioMotion=()=>{video.pause()};
})();
