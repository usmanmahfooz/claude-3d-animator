# Interaction and accessibility design

The atlas uses semantic HTML, native form controls and dialogs, CSS Flexbox/Grid with responsive breakpoints, and a Canvas 2D renderer with a progressive resolution cache. Native browser APIs (Pointer Events, ResizeObserver, IntersectionObserver and requestAnimationFrame) keep the initial experience lightweight; a framework or eager video loading would add weight without improving this particular static site.

The design targets relevant [WCAG 2.2 AA](https://www.w3.org/TR/WCAG22/) requirements:

- **Keyboard and alternative input (2.1.1, 2.5.1, 2.5.7):** Search and Grid provide access to every style without manipulating canvas. Arrow keys and the Move buttons provide alternatives to drag. Zoom buttons and reset provide alternatives to pinch. The group select offers equivalent access to visual groups.
- **Focus and navigation (2.4.7, 2.4.11):** Visible focus styling, skip link, focus on view changes, return focus to the originating search result or control when a style dialog closes, Escape for dismissing search or moving controls, and Ctrl/Command+K for search. Main content never depends on a hover state.
- **Target size (2.5.8):** Interactive atlas controls measured at least 24 × 24 CSS pixels; most touch controls are 44 × 44 or larger. The mobile dock contains visible layout labels.
- **Reflow and contrast (1.4.3, 1.4.10):** Responsive controls, mobile and desktop layouts, scrollable short-height viewports, wider details and readable text. Sampled key foreground/background text contrast ratios range from 7.97:1 to 17.35:1.
- **Motion and feedback (2.2.2, 4.1.3):** Reduced-motion preference, explicit atlas and featured-motion pause buttons, on-demand high-resolution animations, status announcements, loading/error feedback, and native media controls.

Browser checks covered 320×640, 360×740, 390×844, 768×1024, 844×390, 1024×768, 1280×720, 1366×768, 1440×900 and 1920×1080. Globe, Bubbles and Drift were verified to fit without horizontal overflow. Grid and detail dialogs were checked at mobile, tablet, laptop and large desktop sizes. The initial atlas requests no MP4 or GIF, preserves progressive 12× zoom, and supports keyboard search, focus restoration, and reduced motion. These checks are an improvement pass, not a claim of complete independent WCAG certification.

References: [W3C WCAG 2.2 quick reference](https://www.w3.org/WAI/WCAG22/quickref/), [Target size minimum](https://www.w3.org/WAI/WCAG22/Understanding/target-size-minimum), and [Dragging movements](https://www.w3.org/WAI/WCAG22/Understanding/dragging-movements).
