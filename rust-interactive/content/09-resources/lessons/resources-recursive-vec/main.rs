enum Tree { Leaf(i32), Branch(Vec<Tree>) }
fn sum(tree:&Tree)->i32 {
    match tree { Tree::Leaf(value)=>*value, Tree::Branch(children)=>children.iter().map(sum).sum() }
}
fn main(){
    let tree=Tree::Branch(vec![Tree::Leaf(2),Tree::Branch(vec![Tree::Leaf(3)])]);
    println!("sum={}",sum(&tree));
}
