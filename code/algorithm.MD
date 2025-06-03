```mermaid

stateDiagram-v2

    state Algorithm_A
    {
        direction TB

        [*] --> Mapinit
        state if <<choice>>

        state SearchPair {
            
            [*] --> data.map_1
            state if_SearchPair <<choice>>
            if_SearchPair --> data.map_1
            data.map_1 --> data.pair_1
            data.pair_1 --> if_SearchPair
            if_SearchPair --> [*]

                note left of data.map_1
                    all data.map is same.
                end note
        }
        
        state MakePair {
            state if_MakePair <<choice>>

            [*] --> a
            data.map_2 --> if_MakePair
            if_MakePair --> a
            if_MakePair --> b
        }

        state MovePair {
            [*] --> [*]
        }

        hogehogehogehogehoge

        Mapinit --> SearchPair
        SearchPair --> MakePair
        MakePair --> MovePair
        MovePair --> if
        if --> SearchPair:can create pair

        if --> [*]:can not create pair
    }
```