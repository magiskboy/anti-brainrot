import csv
import math
import random
import time
import matplotlib.pyplot as plt

def chunk(data, n):
    return [data[i:i+n] for i in range(0, len(data), n)]

def vec_mul(u, v):
    return sum(i * j for i, j in zip(u, v))

def vec_add(u, v):
    return [i + j for i, j in zip(u, v)]

def vec_sub(u, v):
    return [i - j for i, j in zip(u, v)]

def scalar_vec_mul(k, u):
    return [k * i for i in u]

def transpose(X):
    X_T = [[0 for j in range(len(X))] for i in range(len(X[0]))]
    for i in range(len(X)):
        for j in range(len(X[0])):
            X_T[j][i] = X[i][j]
    return X_T

def mat_vec_mul(X, theta):
    Z = []
    for row in X:
        val = vec_mul(row, theta)
        Z.append(val)
    return Z

def mat_mul(X, Y):
    Y_T = transpose(Y)
    Z = [[0 for j in range(len(Y_T))] for i in range(len(X))]

    for i in range(len(X)):
        for j in range(len(Y_T)):
            Z[i][j] = vec_mul(X[i], Y_T[j]) 

    return Z

def mat_scale(X, mins, maxs):
    result = []

    for row in X:
        scaled = [
            (row[j] - mins[j]) / (maxs[j] - mins[j])
            if maxs[j] != mins[j] else 0
            for j in range(len(row))
        ]
        result.append(scaled)

    return result

def train(X_train, y_train, X_eval, y_eval, learning_rate=5e-3, n_iter=3000, early_stopping=True):
    m = len(y_train)

    theta = [random.random() for _ in range(len(X_train[0]))]
    loss, eval_loss = [], []
    
    patience = 10
    best_loss, best_theta, counter = float('inf'), theta.copy(), 0

    X_T = transpose(X_train)

    for i in range(n_iter):
        y_pred = mat_vec_mul(X_train, theta)
        loss.append(sum((i-j)**2 for i, j in zip(y_pred, y_train)) / (2 * m))
        eval_loss.append(sum((i-j)**2 for i, j in zip(mat_vec_mul(X_eval, theta), y_eval)) / (2 * len(y_eval)))

        if early_stopping:
            if eval_loss[-1] <= best_loss:
                best_loss = eval_loss[-1]
                best_theta = theta.copy()
                counter = 0
            else:
                counter += 1

            if counter >= patience:
                return best_theta, loss, eval_loss

        delta_theta = scalar_vec_mul((learning_rate / m), mat_vec_mul(X_T, [i - j for i, j in zip(y_pred, y_train)]))
        theta = vec_sub(theta, delta_theta)

    return theta, loss, eval_loss

def predict(X, theta):
    return mat_vec_mul(X, theta)

def evaluate(X, y, theta):
    y_pred = predict(X, theta)
    
    mse = sum((i-j)**2 for i, j in zip(y_pred, y)) / len(y)
    return math.sqrt(mse)

def k_fold_split(X, y, k=5):
    dataset = list(zip(X, y))
    folds = chunk(dataset, (len(dataset) + k - 1) // k)

    for i in range(k):
        eval_set = folds[i]
        train_set = [
            sample
            for j, fold in enumerate(folds)
            if j != i
            for sample in fold
        ]

        X_train, y_train = zip(*train_set)
        X_eval, y_eval = zip(*eval_set)
        
        yield (
            list(X_train), list(y_train),
            list(X_eval), list(y_eval)
        )

def model_selection(X, y, k=5):
    dataset = list(zip(X, y))
    folds = chunk(dataset, (len(dataset) + k - 1) // k)

    for i in range(k):
        eval_set = folds[i]
        train_set = [
            sample
            for j, fold in enumerate(folds)
            if j != i
            for sample in fold
        ]

        X_train, y_train = zip(*train_set)
        X_eval, y_eval = zip(*eval_set)

        # Scale to 0-1
        mins = [min(row[i] for row in X_train) for i in range(len(X_train[0]))]
        maxs = [max(row[i] for row in X_train) for i in range(len(X_train[0]))]
        X_train = mat_scale(X_train, mins, maxs)
        X_eval = mat_scale(X_eval, mins, maxs)
        X_test = mat_scale(X_test, mins, maxs)

        # Add bias
        X_train = [row + [1] for row in X_train]
        X_eval = [row + [1] for row in X_eval]
        X_test = [row + [1] for row in X_test]

        # Training
        theta, loss, eval_loss = train(X_train, y_train, X_eval, y_eval)

        print('Time ID: ', time_id)
        print("Train RMSE:", evaluate(X_train, y_train, theta))
        print("Eval RMSE:", evaluate(X_eval, y_eval, theta))
        print("Test RMSE:", evaluate(X_test, y_test, theta))

        plt.figure()
        plt.plot(loss, label='Train loss')
        plt.plot(eval_loss, label='Eval loss')
        plt.xlabel('Iteration')
        plt.ylabel('Loss')
        plt.title('Training and Evaluation Loss')
        plt.legend()
        plt.grid(True)
        plt.savefig(f'plot_{time_id}.png', dpi=300, bbox_inches="tight")
        plt.close()

if __name__ == '__main__':
    # Load dataset from CSV
    X, y = [], []
    with open('./BostonHousing.csv', 'r') as f:
        reader = csv.reader(f);
        
        # ignore column names
        next(reader)

        for row in reader:
            r = list(map(float, row))
            X.append(r[:-1])
            y.append(r[-1]) 
       
     
