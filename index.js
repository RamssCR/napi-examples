import bindings from 'bindings'

const { doubleUp } = bindings('Bindings')

const value = 155
doubleUp(value, (result) => { console.log(`${value} -> ${result}`) }) // 155 -> 310