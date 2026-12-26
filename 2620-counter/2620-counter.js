/**
 * @param {number} n
 * @return {Function} counter
 */
var createCounter = function(n) {
    
    return function() {
        return n++;
    };
};

/** 
 * const counter = createCounter(10)
 * counter() // 10
 * counter() // 11
 * counter() // 12
 */

 /** // Real Driver Code -raj.
 * const counter = createCounter(10);
 * const calls =["call", "call" , "call"];
 * for(let i=0; i< calls.length; i++){
        const val= counter();
    } 
 */