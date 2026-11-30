import bindings from 'bindings'

const { createAccumulator } = bindings('Bindings')
const accumulator = createAccumulator()

console.log(accumulator.add(20))
console.log(accumulator.subtract(8.5))
console.log(accumulator.multiply(3))
console.log(accumulator.divide(1.5))

accumulator.reset()

console.log(accumulator.get())