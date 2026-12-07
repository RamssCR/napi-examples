declare module 'bindings' {
    type Accumulator = {
        add: (value: number) => number
        subtract: (value: number) => number
        multiply: (value: number) => number
        divide: (value: number) => number
        get: () => number
    }

    type Grades = [number, number, number, number]

    type Modules = {
        createAccumulator: () => Accumulator
        createArrayBuffer: (byteLength: number) => ArrayBuffer
        getBufferedCharacters: () => ArrayBuffer
        xorBuffer: (data: Buffer, key: number) => Buffer
        rotate: (grades: Grades, rotation: number) => Grades
        reducer: (values: Int32Array) => Promise<number>
        doubleUp: (value: number) => (doubled: number) => void
    }

    function bindings(module: string): Modules
    export = bindings
}