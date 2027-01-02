# Instructions for Claude

## Project document

`docs/PROJECT.md` holds the product facts, current state, decisions, plans and open questions.

- Read it before starting work.
- Update it in the same turn whenever anything changes, is added or is decided, even if no code changes.
- Edit the relevant section rather than adding a log, and change the "Last updated" date.
- Mark something as working only once the user has confirmed it.
- Keep it concise.

## Header flowerboxes

Every header in `src/` starts with a flowerbox giving the class name and a brief description.

- Update it in the same change whenever what the class does changes.
- Add one to every new header, in the style of `src/Core/laneTimer.h`.
- Keep it to one line of description, two at most. Usage details go in the comment above the class.

## Folders and namespaces

Namespaces match the folder structure under `src/`: code in `src/Forms/timingScreen/` is in namespace
`Forms::timingScreen`. Keep to this when adding or moving code. Screens, dialogs and panels with a `.ui`
file go in their own folder under `src/Forms/`.
