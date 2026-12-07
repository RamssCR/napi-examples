import { describe, test } from 'node:test'
import assert from 'node:assert/strict'
import bindings from 'bindings'

describe('Number (Native Implementation): Accumulation', () => {
  const { createAccumulator } = bindings('Bindings')
  const accumulator = createAccumulator()

  test('validates initial value is zero', () => {
    assert.equal(accumulator.get(), 0)
  })

  test('adds up to the accumulator', () => {
    assert.equal(accumulator.add(150), 150)
  })

  test('subtracts from the accumulator', () => {
    assert.equal(accumulator.subtract(25), 125)
  })

  test("multiplies the accumulator's current value", () => {
    assert.equal(accumulator.multiply(2), 250)
  })

  test("divides the accumulator's current value", () => {
    assert.equal(accumulator.divide(25), 10)
  })

  test('dividing by zero throws an error', () => {
    assert.throws(() => accumulator.divide(0), Error)
  })

  test("'get' method remains with a valid current value", () => {
    assert.equal(accumulator.get(), 10)
  })
})