/**
 * @param {string} val
 * @return {Object}
 */
var expect = function(val) {
    return {
        toBe: function(otherVal){
            if(val === otherVal) return true;
            throw new Error("Not Equal");
        },
        notToBe: function(otherVal){
            if(val !== otherVal) return true;
            throw new Error("Equal");
        }
    
    }
};

/**
 * expect(5).toBe(5); // true
 * expect(5).notToBe(5); // throws "Equal"
 */

//  1. 'NaN' ; for  '{}' even object-wise and value-wise bith different. ; for further check README.md file.
// expect(NaN).toBe(NaN) → throws Error("Not Equal") because NaN === NaN is false.

// expect(NaN).notToBe(NaN) → returns true because NaN !== NaN is true.
// That's a classic JavaScript quirk: even though both sides are NaN, strict equality treats them as unequal.
