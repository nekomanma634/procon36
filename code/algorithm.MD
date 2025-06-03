```mermaid

stateDiagram-v2

    state Algorithm_A
    {
        direction LR
        
        [*] --> Mapinit
        state if <<choice>>

        Mapinit --> SearchPair
        SearchPair --> MakePair
        MakePair --> MovePair
        MovePair --> if
        if --> SearchPair:can create pair

        if --> [*]:can not create pair
    }

```