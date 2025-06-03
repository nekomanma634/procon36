```mermaid

stateDiagram-v2
direction LR

    state Algorithm_A
    {
        state if <<choice>>

        [*] --> Mapinit

        Mapinit --> SearchPair
        SearchPair --> MakePair
        MakePair --> MovePair
        MovePair --> if
        if --> SearchPair

        if --> [*]
    }

```