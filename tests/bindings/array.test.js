import { describe, test } from 'node:test'
import assert from 'node:assert/strict'
import bindings from 'bindings'

describe('Array (Native Implementation): Rotation', () => {
  const { rotate } = bindings('Bindings')

  test('rotates a tuple of 4 elements', () => {
    const grades = [37, 110, 199, 267]
    const rotation = 20

    const actual = rotate(grades, rotation)
    const expected = [57, 130, 219, 287]

    assert.deepEqual(actual, expected)
  })

  test('values past 359 wrap around to zero onwards', () => {
    const grades = [200, 250, 300, 350]
    const rotation = 60

    const actual = rotate(grades, rotation)
    const expected = [260, 310, 0, 50]

    assert.deepEqual(actual, expected)
  })

  test('values past 0 - with a negative rotation - wrap around to 359 backwards', () => {
    const grades = [260, 310, 0, 50]
    const rotation = -60

    const actual = rotate(grades, rotation)
    const expected = [200, 250, 300, 350]

    assert.deepEqual(actual, expected)
  })

  test('throws if either the grades or the rotation value are not the correct types', () => {
    const grades = { first: 200, second: 250, third: 300, fourth: 350 }
    const rotation = "60"

    assert.throws(() => rotate(grades, rotation), TypeError)
  })

  test('throws if the array of grades contains at least a non-numerical value', () => {
    const grades = [10, "50", 142, 330]
    const rotation = -20

    assert.throws(() => rotate(grades, rotation), TypeError)
  })
})