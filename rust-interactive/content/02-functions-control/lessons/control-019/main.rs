fn main() {
    let mut outer = 0;
    let mut inner_total = 0;
    loop {
        outer += 1;
        loop {
            inner_total += 1;
            break;
        }
        if outer == 2 {
            break;
        }
    }
    println!("outer={} inner={}", outer, inner_total);
}
