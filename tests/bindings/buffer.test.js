import { describe, test } from 'node:test'
import assert from 'node:assert/strict'
import bindings from 'bindings'

describe('Buffer (Native Implementation): Encryptation', () => {
  const { xorBuffer } = bindings('Bindings')

  test('encrypts and un-encrypts a string keeping its original value', () => {
    const text = "Hello World!"
    const key = 0x12

    const input = Buffer.from(text)

    let actual = Buffer.from(xorBuffer(input, key)).toString()
    const expected = 'Zw~~}2E}`~v3'

    assert.notEqual(actual, text)
    assert.equal(actual, expected)

    actual = Buffer.from(xorBuffer(Buffer.from(actual), key)).toString()
    assert.equal(actual, text)
  })
})