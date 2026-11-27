# Git & GitHub workflow

## Branches
`main` (always green) <- `develop` <- feature branches. Naming: `<type>/<short-description>`

| Type | Example |
|------|---------|
| `feature/` | `feature/patient-module`, `feature/billing-discounts` |
| `fix/` | `fix/slot-conflict-check` |
| `test/` | `test/appointment-mocks` |
| `docs/` | `docs/readme-update` |
| `chore/` | `chore/add-clang-tidy` |

## Commit messages
`<type>: <imperative summary>` (max ~60 chars), body explains *why*.
Types: `feat`, `fix`, `test`, `refactor`, `docs`, `chore`, `ci`.

TDD pairs (do this for every feature - this is what makes the history show TDD):
```
test: add failing tests for double-booking rejection     <- RED
feat: reject booking when doctor slot is taken           <- GREEN
refactor: extract overlap check into helper              <- REFACTOR (optional)
```

## Suggested order of work (each item = one feature branch + pull request)
1. `chore/project-skeleton` - CMake, README, .gitignore
2. `feature/models-and-repository` - models, IRepository, FileRepository
3. `feature/patient-doctor-modules`
4. `feature/appointment-module` (+ Observer)
5. `feature/billing-module` (+ Strategy, Factory, Adapter)
6. `feature/reports-and-facade` (+ console UI)
7. `ci/github-actions` and `chore/add-clang-tidy` (new tool)

## Pull requests (you need at least one accepted and one rejected/revised)
Open a PR from the feature branch into `develop`, add a reviewer (a teammate, or a second
GitHub account you control), and use this checklist:
- [ ] Tests written first and passing in CI
- [ ] No clang-tidy warnings
- [ ] Commit messages follow the convention
- [ ] README/docs updated if behaviour changed

Suggested evidence: PR #A merged after approval; PR #B gets "Request changes" (for example
"missing test for the cancelled-slot case"), you push a fix commit, then it is approved.
Take screenshots of both review pages.

## Producing a real merge conflict (required) - and resolving it
```bash
git switch develop && git switch -c feature/discount-rules
# edit src/discount.cpp: change the senior age limit from 60 to 65, commit

git switch develop && git switch -c fix/senior-age
# edit the SAME line to 62, commit, then merge it into develop:
git switch develop && git merge fix/senior-age

git switch feature/discount-rules
git merge develop           # CONFLICT in src/discount.cpp
# open the file, pick the correct rule, remove the <<<<<<< ======= >>>>>>> markers
git add src/discount.cpp
git commit                  # message e.g. "merge: resolve senior age limit conflict"
```
Write down in your report: which file, what the two sides were, which version you kept and why,
and that the tests were re-run after the resolution.
