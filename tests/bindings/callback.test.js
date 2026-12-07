import { describe, test } from 'node:test'
import assert from 'node:assert/strict'
import bindings from 'bindings'

describe('Callback (Native Implementation): Double Up', () => {
  const { doubleUp } = bindings('Bindings')

  test('doubles up a number', () => {
    doubleUp(20, (result) => assert.equal(result, 40))
  })

  test('throws if passed a non-numeric value to double up', () => {
    assert.throws(() => doubleUp('10'), TypeError)
  })
})