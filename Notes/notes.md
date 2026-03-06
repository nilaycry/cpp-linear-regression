---

# Gradient Descent — Summary

## What is Gradient Descent?
A general purpose optimization algorithm used to minimize a loss function by iteratively adjusting model weights in the direction of steepest descent.

**Core intuition:** Imagine being blindfolded on a hilly landscape trying to reach the lowest point. You feel the slope beneath your feet and take small steps downhill. Repeat until you reach the bottom.

---

## The Loss Function
Before gradient descent can run, we need a function that measures how wrong our model is. The most common one is **Mean Squared Error (MSE)**:

$$L = \frac{1}{n} \sum_{i=1}^{n} (y_i - \hat{y}_i)^2$$

Where:
- $y_i$ = correct answer
- $\hat{y}_i$ = model prediction
- $n$ = number of training examples

Squaring the errors ensures positive and negative errors don't cancel, and penalizes larger mistakes more heavily.

---

## The Update Rule
For each weight $w_j$:

$$w_j \leftarrow w_j - \alpha \cdot \frac{\partial L}{\partial w_j}$$

Where:
- $\alpha$ = learning rate (step size)
- $\frac{\partial L}{\partial w_j}$ = partial derivative of loss with respect to $w_j$

The **minus sign** is critical — we move opposite to the gradient to go downhill.

For MSE loss this expands to:

$$w_j \leftarrow w_j + \alpha \cdot \frac{1}{n} \sum_{i=1}^{n} x_{ij}(y_i - \hat{y}_i)$$

---

## Why Partial Derivatives?
Because ML models have multiple weights simultaneously. A partial derivative $\frac{\partial L}{\partial w_j}$ measures how much the loss changes when you nudge $w_j$ while holding all other weights constant. The full gradient is just all partial derivatives collected into a vector:

$$\nabla L = \begin{bmatrix} \frac{\partial L}{\partial w_1} \\ \frac{\partial L}{\partial w_2} \\ \vdots \\ \frac{\partial L}{\partial w_n} \end{bmatrix}$$

---

## Three Flavours

| Type | How it works | Pros | Cons |
|---|---|---|---|
| Batch | Gradient over full dataset | Stable | Slow on large data |
| Stochastic (SGD) | Update after every example | Fast | Noisy |
| Mini-batch | Update after small batch (e.g. 32) | Best of both | Most common in practice |

---

## Gradient Descent vs Perceptron Learning Rule

| | Perceptron | Gradient Descent |
|---|---|---|
| Origin | Intuition | Mathematical derivation |
| Loss function | No explicit loss function | Explicit (MSE, cross entropy etc.) |
| Error signal | Binary (-1, 0, 1) | Continuous (any magnitude) |
| Activation function | Step (non-differentiable) | Must be differentiable |
| Update timing | After each example | After full dataset or batch |
| Generality | Binary classification only | Any ML problem |

---

## Key Insight
The perceptron learning rule is essentially an **accidental special case** of gradient descent — Rosenblatt got the right intuition before the full mathematical framework existed. The fundamental difference is that gradient descent is **mathematically derived** from an explicit loss function, making it general enough to power all of modern ML.

---

## What Gradient Descent Enables
- Linear Regression
- Logistic Regression
- Neural Networks
- Deep Learning
- Essentially every modern ML model

---

Save this and paste it into a `.md` file in your notes or repo! Ready to start implementing? 😊