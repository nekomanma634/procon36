```mermaid

stateDiagram-v2

    state Algorithm_A
    {
        direction TB

        [*] --> Mapinit
        state if <<choice>>

        note left of Mapinit
            Temporary map
        end note

        state SearchPair_function {

            [*] --> data.map_1
            state if_SearchPair <<choice>>
            if_SearchPair --> data.map_1: can find pair
            data.map_1 --> data.pair_1: assignment
            data.pair_1 --> if_SearchPair
            if_SearchPair --> [*]:can't find pair

                note left of data.map_1
                    all data.map is same.
                end note
        }
        
        state MakePair_function {
            [*] --> data.pair_2
            state if_MakePair <<choice>>
            data.pair_2 --> data.map_2
            data.map_2 --> if_MakePair
            if_MakePair --> data.pair_2:can create search variable pair
            if_MakePair --> MovePair:can not create search variable pair
            MovePair --> [*]
        }

        Mapinit --> SearchPair_function
        SearchPair_function --> MakePair_function
        MakePair_function --> if
        if --> SearchPair_function:can create pair

        if --> [*]:can not create pair
    }
```