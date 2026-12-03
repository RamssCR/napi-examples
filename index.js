import bindings from 'bindings'

const { reducer } = bindings('Bindings')

const numbers = new Int32Array([10, 20, 30, 40, 50])
const result = await reducer(numbers)

console.log(result)