struct Pair {
    left: i32,
    right: i32,
}

impl Pair {
    fn left_mut(&mut self) -> &mut i32 {
        &mut self.left
    }

    fn right_mut(&mut self) -> &mut i32 {
        &mut self.right
    }

    fn both_mut(&mut self) -> (&mut i32, &mut i32) {
        (&mut self.left, &mut self.right)
    }
}

fn main() {
    let mut direct = Pair { left: 1, right: 2 };
    let left = &mut direct.left;
    let right = &mut direct.right;
    *left += 3;
    *right += 4;
    println!("direct={left} {right}");

    let mut pair = Pair { left: 1, right: 2 };
    let (left, right) = pair.both_mut();
    *left += 3;
    *right += 4;
    println!("both={left} {right}");

    *pair.left_mut() += 1;
    *pair.right_mut() += 1;
    println!("sequential={} {}", pair.left, pair.right);
}
