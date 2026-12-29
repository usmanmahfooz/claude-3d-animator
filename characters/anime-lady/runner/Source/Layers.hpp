#pragma once
// Vector layers from Lady.png. Body units are 1000 x 2400. Portrait units are twice as fine.
namespace lady::art {
inline constexpr char defs[] = R"ART(
<defs>
<linearGradient id="blue"><stop stop-color="#152239"/><stop offset=".34" stop-color="#40577b"/><stop offset=".68" stop-color="#243956"/><stop offset="1" stop-color="#10172b"/></linearGradient>
<linearGradient id="cloud" x2=".9" y2=".5"><stop stop-color="#809bc0"/><stop offset=".38" stop-color="#e0f1ff"/><stop offset=".7" stop-color="#b6d2eb"/><stop offset="1" stop-color="#708bad"/></linearGradient>
<g id="flower" fill="#b8daef">
<path d="M0 0Q-31 -44 0 -52Q31 -44 0 0M0 0Q44 -31 52 0Q44 31 0 0M0 0Q31 44 0 52Q-31 44 0 0M0 0Q-44 31 -52 0Q-44 -31 0 0"/>
<circle r="8" fill="#ffe1ac"/></g>
<linearGradient id="hair" x2=".18" y2="1"><stop stop-color="#393946"/><stop offset=".45" stop-color="#13131f"/><stop offset="1" stop-color="#292c43"/></linearGradient>
<linearGradient id="skin" x2="0" y2="1"><stop stop-color="#e9b9b6"/><stop offset=".38" stop-color="#fff1eb"/><stop offset="1" stop-color="#f6dad7"/></linearGradient>
<linearGradient id="eye" x2="0" y2="1"><stop stop-color="#151528"/><stop offset=".55" stop-color="#555574"/><stop offset="1" stop-color="#bacde5"/></linearGradient>
<linearGradient id="silk" x2=".9" y2=".4"><stop stop-color="#7797bd"/><stop offset=".45" stop-color="#dcefff"/><stop offset="1" stop-color="#91afce"/></linearGradient>
<radialGradient id="pearl" cx=".32" cy=".23" r=".8"><stop stop-color="white"/><stop offset=".5" stop-color="#bdd1e8"/><stop offset=".85" stop-color="#686985"/><stop offset="1" stop-color="#e1f6ff"/></radialGradient>
<radialGradient id="rose"><stop stop-color="#ed858e" stop-opacity=".34"/><stop offset="1" stop-color="#ed858e" stop-opacity="0"/></radialGradient>
<g id="ear">
<path fill="#edc2bf" stroke="#573944" stroke-width="2" d="M224 401C155 345 193 525 241 494Z"/>
<path fill="#bf8588" d="M212 458Q176 393 212 420L202 422Z"/>
</g>
<g id="locks">
<path fill="url(#hair)" stroke="#171421" stroke-width="3" d="M400 104C352 21 210 91 181 194Q134 370 224 412L234 410C344 380 312 187 400 206"/>
<path fill="#11111a" d="M400 205C306 168 355 452 182 380Q278 396 313 252Q343 148 400 205"/>
<path fill="#60606e" opacity=".68" d="M188 302Q182 198 258 147L236 181L280 152L252 185L305 151L269 203L283 194L231 265L239 232L211 271L214 247Z"/>
<path fill="#9894a1" opacity=".55" d="M199 245L219 206L211 228L263 181L237 214L244 213Z"/>
<path fill="none" stroke="#11111b" stroke-width="2" d="M399 168Q342 72 263 158M393 182Q339 119 293 221T171 351M352 213Q308 429 188 388"/>
</g>
<g id="pendant"><g stroke="#5a576d" stroke-width="1.6" fill="url(#pearl)">
<path d="M214 485V571M209 513L214 533L219 513"/>
<circle cx="214" cy="486" r="7"/><circle cx="214" cy="508" r="11"/>
<circle cx="214" cy="539" r="4"/>
<path d="M214 551C175 614 253 614 214 551Z"/>
</g>
<path fill="white" d="M210 568Q201 590 210 589Z"/>
</g></defs>
)ART";
inline constexpr char shoe[] = R"ART(
<g stroke="#26334c" stroke-width="2"><path fill="url(#blue)" d="M465 2199L455 2338Q394 2374 306 2347Q281 2305 396 2260L403 2198Z"/>
</g>
)ART";
inline constexpr char sleeveBack[] = R"ART(
<g stroke="#26334c" stroke-width="2"><path fill="url(#cloud)" d="M315 391Q247 405 238 528C210 816 88 1134 161 1462Q234 1548 380 1368L405 686L340 455Z"/>
<path fill="#536f98" opacity=".45" stroke="none" d="M259 569Q214 941 173 1022L263 880L163 1181L270 1007L212 1391L354 979Z"/>
</g>
)ART";
inline constexpr char skirt[] = R"ART(
<path fill="url(#blue)" stroke="#111a2d" stroke-width="3" d="M363 697Q281 928 267 1488Q229 2045 83 2235Q167 2293 273 2269Q354 2315 484 2284Q593 2323 717 2274Q857 2302 933 2238Q764 1977 731 1463Q700 909 637 697Z"/>
<g fill="#0d182c" opacity=".53">
<path d="M392 737Q312 2040 156 2259L251 2210L273 2269Q258 2163 392 737M447 739Q386 2085 335 2288L417 2216ZM509 770L484 2284L540 2254ZM596 750Q602 1952 717 2274L682 2116ZM614 797Q742 2105 844 2270L778 2112Z"/></g>
<path fill="none" stroke="#8cacc5" stroke-width="5" d="M116 2186Q193 2225 279 2219Q377 2252 482 2230Q612 2267 711 2222Q823 2240 902 2193"/>
)ART";
inline constexpr char belt[] = R"ART(
<path fill="url(#blue)" stroke="#15243c" stroke-width="3" d="M340 614Q500 650 660 614L646 747Q500 778 354 747Z"/>
<path fill="none" stroke="#7e9bb9" stroke-width="7" d="M350 649Q500 691 650 649M355 727Q500 756 645 727"/>
<use href="#flower" transform="translate(500 695) scale(.65) rotate(45)"/>
)ART";
inline constexpr char arms[] = R"ART(
<g stroke="#374361" stroke-width="2">
<path fill="url(#cloud)" d="M736 510Q771 667 810 833Q862 1140 619 1264Q542 1110 447 892L476 785Q693 871 736 510"/>
<path fill="#617c9e" d="M482 784Q566 875 619 1264Q479 1141 448 892Z"/>
<path fill="#f6dbd7" stroke="#915f67" d="M532 820L444 785Q400 768 352 807L322 840Q322 853 357 835L403 819L513 877Z"/>
<path fill="url(#cloud)" d="M265 508Q236 699 188 874Q137 1172 368 1313Q497 1121 561 886L515 805Q288 868 265 508"/>
<path fill="#587394" d="M515 805Q455 883 368 1313Q495 1204 561 886Z"/>
<path fill="#fce5df" stroke="#915f67" d="M487 854Q561 805 591 817L670 848Q684 861 655 857L610 843L670 870Q679 882 651 878L606 861L652 888Q656 899 634 894L581 877L611 902Q612 915 587 905L524 884L484 892Z"/>
<path fill="#e7f4ff" d="M477 828L506 814L536 908L497 938Z"/>
</g>
<path fill="#6584a7" opacity=".46" d="M242 714Q272 843 447 839Q287 880 242 714M190 940Q256 1058 401 947Q278 1098 190 940M236 1132L367 1225L291 1198ZM760 720Q732 810 614 802Q714 842 760 720M793 904Q710 1048 599 982Q713 1084 793 904"/>
)ART";
inline constexpr char neck[] = R"ART(
<path fill="url(#skin)" d="M321 513L315 677L400 847L485 677L479 513Z"/>
<path fill="#bc8189" opacity=".55" d="M318 550L316 644L421 701L481 605L482 543Z"/>
)ART";
inline constexpr char nose[] = R"ART(
<path fill="#d89491" opacity=".48" d="M215 425Q314 435 356 237Q401 210 444 237Q486 435 585 425L565 209L400 154L235 209Z"/>
<path fill="#cf9191" d="M398 447L389 481L402 489L395 480Z"/>
<path fill="#fff" d="M403 461L407 480L401 476Z"/>
)ART";
}
