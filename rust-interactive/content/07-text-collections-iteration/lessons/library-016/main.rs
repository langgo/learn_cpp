fn main() {
    let mut stack = vec![10];
    stack.push(20);
    println!("stack={stack:?}");
    println!("pop={:?}, len={}", stack.pop(), stack.len());
    println!("pop={:?}", stack.pop());
    println!("empty={:?}, len={}", stack.pop(), stack.len());
}
