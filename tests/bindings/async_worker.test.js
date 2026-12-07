import { describe, test } from 'node:test'
import assert from 'node:assert/strict'
import bindings from 'bindings'

describe('Async Operations (Native Implementation): Reducer', () => {
  const { reducer } = bindings('Bindings')

  test('reduces an array of 32-bit integers', async () => {
    const values = new Int32Array([10, 20, 30, 40, 50])
    
    const expected = 150
    const actual = await reducer(values)

    assert.equal(actual, expected)
  })

  test('throws if the argument is not a typed array', async () => {
    await assert.rejects(async () => reducer(0), TypeError)
  })

  test('throws if the argument is not of type Int32Array', async () => {
    await assert.rejects(async () => reducer(new Int16Array([10, 20])), TypeError)
  })
})