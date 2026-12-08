```
//// TODO def:
[ ] swap default p from [, to [.
[ ] curly braces support (punctuation)
[ ] curly braces support (capitalization)
[ ] curly braces support (repitition)
[ ] capitalization translation
[ ] repitition translation

//// FUTURE plans:
[ ] backtracking for unstable p support (backwards compatibility)
    idea: run first pass normally, then notify user if different translation layer needed to be used 
    (errors/symbols left over)
[ ] warn user that curly braces may be necessary (loose punctuation found with no brace)
    (translation halts, output output up to problem point)
[ ] support for other letter variants (o with *)
[ ] support for other letter variants (arrow w)
[ ] support for other letter variants (. instead of commas)

<-'/<-'/<-'/<-'/<-'/<-'/<-'/<-'/<-'/
```

![grammar version 4 for CYBOL arranged by purpose. different branches of the grammar either stop a fragment; recurse the current node; repeat; capitalize; or allow for punctuation to be inserted.](grammar_purposes.png)
errata:   
forgot to mark <repeated_fragment> in <repeated_fragment> as recurse

```
new cybol workflow idea {{

pointer whose job it is to point at last-processed char
pointer whose job it is to point at first char of found symbol

comparing the two allows translator to detect capitalizations! 
checks: 
1. is there at least one char between the two?
2. are any of the chars in question duplicates? (first from letter compared to betweenies)

still need some recovery capabilities for:
1. user messed up
2. user duplicated letters but also the next letter starts with a char from previous duplicate
}}
```