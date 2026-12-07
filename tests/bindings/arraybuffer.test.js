import { describe, test } from 'node:test'
import assert from 'node:assert/strict'
import bindings from 'bindings'

const { createArrayBuffer, getBufferedCharacters } = bindings('Bindings')

describe('ArrayBuffer (Native Implementation): Chars', () => {
  test('gets a buffered array of characters', () => {
    const characters = getBufferedCharacters()
    assert.equal(characters.byteLength, 8)

    const view = new Uint8Array(characters)
    
    assert.equal(String.fromCharCode(view.at(0)), 'N')
    assert.equal(String.fromCharCode(view.at(1)), 'A')
    assert.equal(String.fromCharCode(view.at(2)), 'P')
    assert.equal(String.fromCharCode(view.at(3)), 'I')
  })
})

describe('ArrayByffer (Native Implementation): Dynamic Memory from C++', () => {
  test('safely creates an ArrayBuffer from C++', () => {
    const characters = createArrayBuffer(4)
    assert.ok(characters instanceof ArrayBuffer, 'object must be of type ArrayBuffer')

    const view = new Uint8Array(characters)

    view[0] = 'N'
    view[1] = 'A'
    view[2] = 'P'
    view[3] = 'I'

    view.forEach(char => assert.equal(typeof String.fromCharCode(char), 'string'))
    // End of scope: Here, C++ frees dynamic memory itself instead of V8. 
  })

  test('throws if the required byte length is not of numeric type', () => {
    assert.throws(() => createArrayBuffer('4'), TypeError)
  })
})