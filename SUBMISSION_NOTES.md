# Vector portal submission — draft (do NOT submit yet)

Project: AgroTimer — Intelligent Plant Monitoring and Automated
Irrigation System. Mini Project, project 41040.
Deadline: 06 Dec 2026. Status on the portal: Assigned, nothing
submitted yet.

## What the portal form takes

- **Label:** AgroTimer — Intelligent Plant Monitoring and Automated
  Irrigation System
- **Project URL:** <paste the GitHub repo link here once the repo
  is created>
- **Submission Notes:** (draft below)

## Draft submission notes

AgroTimer is an LPC2148-based irrigation controller built in Keil
uVision 5.29. It reads soil moisture and LM35 temperature through
the ADC, waters automatically at 06:00 and 18:00 when the soil is
below 35% and stops at 60% or after 120 seconds, and supports manual
control, keypad configuration (SW3/EINT1) and a latched emergency
stop (SW4/EINT2, FIQ). The repo has the complete Keil project and
modular source with simple-English comments, the circuit pin list,
and a 10-slide code-flow deck. Build: 0 errors, 0 warnings.

## Steps left (in order)

1. GitHub repo — DONE 2026-12-02: https://github.com/mtqahmdtpcr/AgroTimer
   (Public, MIT License, C .gitignore, main branch). Push this
   `AgroTimer_github_ready` folder as the repo contents — it is now
   the v10 code (AGROTIMER-44513bdd, 0 errors, 0 warnings).
2. Add to the repo, if available: hardware/LCD photos, a short demo
   video, a UART log capture, and a circuit diagram image. The
   abstract asks for these as student deliverables; none are on
   file yet.
3. Paste the repo link + the notes above into the portal (Label +
   Project URL + Submission Notes) and submit.
4. After submission: hardware verification, GitHub review,
   explanation/viva and final evaluation — all before 06 Dec 2026.

## What is already in this folder (ready to push)

- `src/` — 29 source files from the final verified build
  AGROTIMER-44513bdd (0 errors, 0 warnings, PROTEUS_MODE 0)
- `AGROTIMER.uvproj`, `AGROTIMER.uvopt`, `Startup.s`,
  `EventRecorderStub.scvd` — the Keil project, copied from that
  same verified build
- `README.md`, `CIRCUIT.md`, `.gitignore`
- `docs/agrotimer-code-flow.pdf` — the 10-slide code-flow deck

## Deliberately NOT included

- `Objects/` and `Listings/` (build artefacts — rebuildable)
- `lcd.c_bkp` / `lcd.h_bkp` (old backups)
- `main_delay_test.c` / `main_stopwatch_test.c` (test mains, not
  part of the submitted project)
